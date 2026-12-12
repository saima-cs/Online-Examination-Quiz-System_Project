// ============================================================
//  Online Examination & Quiz System - C++ backend
//  Web framework: cpp-httplib (httplib.h)   JSON: nlohmann (json.hpp)
//  Run this program from inside the "backend" folder.
// ============================================================

#include "httplib.h"
#include "json.hpp"

#include <exception>
#include <iostream>
#include <string>

#include "Student.h"
#include "Authentication.h"
#include "Examination.h"
#include "Quiz.h"
#include "Results.h"

using json = nlohmann::json;

// Paths are relative to the "backend" folder
const std::string STUDENTS_FILE = "../database/students.txt";
const std::string RESULTS_FILE  = "../database/results.txt";
const std::string CSV_FILE      = "../database/student_records.csv";   // opens in Excel
const std::string FRONTEND_DIR  = "../frontend";
const int         SERVER_PORT   = 18080;

// ---------------------- helper functions ----------------------

void sendJson(httplib::Response& res, int status, const json& body) {
    res.status = status;
    res.set_content(body.dump(), "application/json");
}

void sendError(httplib::Response& res, int status, const std::string& message) {
    json body;
    body["success"] = false;
    body["message"] = message;
    sendJson(res, status, body);
}

json studentToJson(const Student& s) {
    json j;
    j["rollNumber"] = s.rollNumber;
    j["fullName"]   = s.fullName;
    j["program"]    = s.program;
    j["semester"]   = s.semester;
    j["section"]    = s.section;
    j["email"]      = s.email;
    return j;
}

// Checks the login token. On success "student" holds the logged-in student.
bool requireLogin(const httplib::Request& req, httplib::Response& res, Student& student) {
    std::string token = req.get_header_value("X-Token");
    std::string roll;

    if (!getSessionRoll(token, roll)) {
        sendError(res, 401, "Please log in first.");
        return false;
    }

    Student students[MAX_STUDENTS];
    int count = loadStudents(STUDENTS_FILE, students, MAX_STUDENTS);
    int index = findStudentByRoll(students, count, roll);

    if (index == -1) {
        sendError(res, 401, "Student record not found.");
        return false;
    }

    student = students[index];
    return true;
}

json questionsToJson(const Question questions[], int count) {
    json list = json::array();
    for (int i = 0; i < count; i++) {
        json q;
        q["id"]      = questions[i].id;
        q["text"]    = questions[i].text;
        q["options"] = json::array();
        for (int k = 0; k < 4; k++) {
            q["options"].push_back(questions[i].options[k]);
        }
        // NOTE: the correct answer is NOT sent to the browser
        list.push_back(q);
    }
    return list;
}

// Reads body["answers"] into the array (-1 = not answered). Returns the answer count.
int readAnswers(const json& body, int answers[], int maxCount) {
    for (int i = 0; i < maxCount; i++) {
        answers[i] = -1;
    }

    if (!body.contains("answers") || !body["answers"].is_array()) {
        return 0;
    }

    int count = 0;
    for (size_t i = 0; i < body["answers"].size() && count < maxCount; i++) {
        const json& item = body["answers"][i];
        if (item.is_number_integer()) {
            int value = item.get<int>();
            if (value >= 0 && value <= 3) {
                answers[count] = value;
            }
        }
        count++;
    }
    return count;
}

json summaryToJson(const ScoreSummary& s) {
    json j;
    j["correct"]        = s.correct;
    j["totalQuestions"] = s.totalQuestions;
    j["marks"]          = s.marks;
    j["totalMarks"]     = s.totalMarks;
    j["percentage"]     = s.percentage;
    j["grade"]          = s.grade;
    j["status"]         = s.status;
    return j;
}

void updateExcelFile();      // defined below

bool saveSummary(const std::string& roll, const std::string& type,
                 const std::string& title, const ScoreSummary& s) {
    Result r;
    r.rollNumber = roll;
    r.type       = type;
    r.title      = title;
    r.score      = s.marks;
    r.total      = s.totalMarks;
    r.percentage = s.percentage;
    r.grade      = s.grade;
    r.date       = currentDateTime();

    bool saved = saveResult(RESULTS_FILE, r);
    if (saved) {
        updateExcelFile();
    }
    return saved;
}

// Rebuild the Excel file with the records of all students
void updateExcelFile() {
    if (!exportRecordsToCsv(STUDENTS_FILE, RESULTS_FILE, CSV_FILE)) {
        std::cout << "WARNING: could not update " << CSV_FILE
                  << " (is it open in Excel? Close it. It will be updated at the next sign up or result.)"
                  << std::endl;
    }
}

// ---------------------- main program ----------------------

int main() {
    httplib::Server server;

    // Allow the frontend to talk to the backend (also when opened with Live Server)
    server.set_default_headers({
        { "Access-Control-Allow-Origin",  "*" },
        { "Access-Control-Allow-Headers", "Content-Type, X-Token" },
        { "Access-Control-Allow-Methods", "GET, POST, OPTIONS" }
    });
    server.Options(R"(.*)", [](const httplib::Request&, httplib::Response& res) {
        res.status = 204;
    });

    // If anything unexpected goes wrong, send a clean JSON error
    server.set_exception_handler([](const httplib::Request&, httplib::Response& res, std::exception_ptr) {
        sendError(res, 400, "Invalid request data.");
    });

    // ---------- POST /api/login ----------
    server.Post("/api/login", [](const httplib::Request& req, httplib::Response& res) {
        json body = json::parse(req.body, nullptr, false);
        if (body.is_discarded() || !body.is_object()) {
            sendError(res, 400, "Invalid request.");
            return;
        }

        std::string fullName   = body.value("fullName", "");
        std::string rollNumber = body.value("rollNumber", "");

        Student students[MAX_STUDENTS];
        int count = loadStudents(STUDENTS_FILE, students, MAX_STUDENTS);

        Student found;
        AuthStatus status = authenticate(fullName, rollNumber, students, count, found);

        if (status != AUTH_OK) {
            int code = 400;                                   // format problems
            if (status == AUTH_NOT_FOUND || status == AUTH_NAME_MISMATCH) {
                code = 401;                                   // wrong details
            }
            sendError(res, code, authMessage(status));
            return;
        }

        json out;
        out["success"] = true;
        out["message"] = authMessage(status);
        out["token"]   = createSession(found.rollNumber);
        out["student"] = studentToJson(found);
        sendJson(res, 200, out);
    });

    // ---------- POST /api/signup ----------
    // A new student registers his / her full name and roll number.
    server.Post("/api/signup", [](const httplib::Request& req, httplib::Response& res) {
        json body = json::parse(req.body, nullptr, false);
        if (body.is_discarded() || !body.is_object()) {
            sendError(res, 400, "Invalid request.");
            return;
        }

        std::string cleanName;
        std::string cleanRoll;
        SignupStatus status = validateSignup(body.value("fullName", ""), body.value("rollNumber", ""),
                                             cleanName, cleanRoll);

        // Semester, section and email (sent by the Sign Up page). If they are missing they stay "not set".
        int         semester = 0;
        std::string section  = "";
        std::string email    = "";
        bool        hasProfile = body.contains("semester") || body.contains("section") || body.contains("email");

        if (status == SIGNUP_OK && hasProfile) {
            if (body.contains("semester") && body["semester"].is_number_integer()) {
                semester = body["semester"].get<int>();
            }
            section = body.value("section", "");
            email   = body.value("email", "");

            ProfileStatus profileStatus = validateProfile(semester, section, email);
            if (profileStatus != PROFILE_OK) {
                sendError(res, 400, profileMessage(profileStatus));
                return;
            }
        }

        Student newStudent;
        if (status == SIGNUP_OK) {
            newStudent.rollNumber = cleanRoll;
            newStudent.fullName   = cleanName;
            newStudent.program    = cleanRoll.substr(2, 4);     // BSCS
            newStudent.semester   = semester;                   // 0 = not set
            newStudent.section    = section;
            newStudent.email      = email;

            AddStudentResult added = addStudent(STUDENTS_FILE, newStudent);
            if (added == ADD_ALREADY_EXISTS) {
                status = SIGNUP_ROLL_EXISTS;
            } else if (added == ADD_FILE_ERROR) {
                status = SIGNUP_SAVE_FAILED;
            } else {
                updateExcelFile();                              // add the student to the Excel file
            }
        }

        if (status != SIGNUP_OK) {
            int code = 400;
            if (status == SIGNUP_ROLL_EXISTS) {
                code = 409;
            } else if (status == SIGNUP_SAVE_FAILED) {
                code = 500;
            }
            sendError(res, code, signupMessage(status));
            return;
        }

        json out;
        out["success"] = true;
        out["message"] = signupMessage(status);
        out["student"] = studentToJson(newStudent);
        sendJson(res, 201, out);
    });

    // ---------- POST /api/logout ----------
    server.Post("/api/logout", [](const httplib::Request& req, httplib::Response& res) {
        removeSession(req.get_header_value("X-Token"));
        json out;
        out["success"] = true;
        out["message"] = "Logged out.";
        sendJson(res, 200, out);
    });

    // ---------- GET /api/profile ----------
    server.Get("/api/profile", [](const httplib::Request& req, httplib::Response& res) {
        Student student;
        if (!requireLogin(req, res, student)) return;

        json out;
        out["success"] = true;
        out["student"] = studentToJson(student);
        sendJson(res, 200, out);
    });

    // ---------- POST /api/profile/update ----------
    // The logged-in student changes his / her semester, section and email.
    server.Post("/api/profile/update", [](const httplib::Request& req, httplib::Response& res) {
        Student student;
        if (!requireLogin(req, res, student)) return;

        json body = json::parse(req.body, nullptr, false);
        if (body.is_discarded() || !body.is_object()) {
            sendError(res, 400, "Invalid request.");
            return;
        }

        int semester = 0;
        if (body.contains("semester") && body["semester"].is_number_integer()) {
            semester = body["semester"].get<int>();
        }
        std::string section = body.value("section", "");
        std::string email   = body.value("email", "");

        ProfileStatus status = validateProfile(semester, section, email);
        if (status != PROFILE_OK) {
            sendError(res, 400, profileMessage(status));
            return;
        }

        if (!updateStudentProfile(STUDENTS_FILE, student.rollNumber, semester, section, email)) {
            sendError(res, 500, "Could not save your profile. Please try again.");
            return;
        }
        updateExcelFile();

        student.semester = semester;
        student.section  = section;
        student.email    = email;

        json out;
        out["success"] = true;
        out["message"] = profileMessage(status);
        out["student"] = studentToJson(student);
        sendJson(res, 200, out);
    });

    // ---------- GET /api/exam/questions?subject=ict (or english) ----------
    // Gives the student 10 random questions from the bank of 50 (easy, medium, hard).
    server.Get("/api/exam/questions", [](const httplib::Request& req, httplib::Response& res) {
        Student student;
        if (!requireLogin(req, res, student)) return;

        ExamSubject subject = examSubjectFromName(req.get_param_value("subject"));
        if (subject == SUBJECT_INVALID) {
            sendError(res, 400, "Unknown exam subject.");
            return;
        }

        Question questions[MAX_QUESTIONS];
        int remainingSeconds = 0;
        int count = startExamPaper(student.rollNumber, subject, questions, MAX_QUESTIONS, remainingSeconds);

        json list = questionsToJson(questions, count);
        for (int i = 0; i < count; i++) {
            list[i]["difficulty"] = getQuestionDifficulty(questions[i].id);
        }

        json out;
        out["success"]          = true;
        out["title"]            = getExamTitle(subject);
        out["durationMinutes"]  = EXAM_DURATION_MINUTES;
        out["remainingSeconds"] = remainingSeconds;
        out["marksPerQuestion"] = EXAM_MARKS_PER_QUESTION;
        out["totalMarks"]       = count * EXAM_MARKS_PER_QUESTION;
        out["bankSize"]         = EXAM_BANK_SIZE;
        out["questions"]        = list;
        sendJson(res, 200, out);
    });

    // ---------- POST /api/exam/submit ----------
    server.Post("/api/exam/submit", [](const httplib::Request& req, httplib::Response& res) {
        Student student;
        if (!requireLogin(req, res, student)) return;

        json body = json::parse(req.body, nullptr, false);
        if (body.is_discarded() || !body.is_object()) {
            sendError(res, 400, "Invalid request.");
            return;
        }

        ExamSubject subject = examSubjectFromName(body.value("subject", ""));
        if (subject == SUBJECT_INVALID) {
            sendError(res, 400, "Unknown exam subject.");
            return;
        }

        int answers[MAX_QUESTIONS];
        int answerCount = readAnswers(body, answers, MAX_QUESTIONS);

        ScoreSummary summary;
        if (!gradeExamPaper(student.rollNumber, subject, answers, answerCount, summary)) {
            sendError(res, 400, "No running exam found. Please start the examination again.");
            return;
        }

        bool saved = saveSummary(student.rollNumber, "Exam", getExamTitle(subject), summary);

        json out = summaryToJson(summary);
        out["success"] = true;
        out["saved"]   = saved;
        out["title"]   = getExamTitle(subject);
        sendJson(res, 200, out);
    });

    // ---------- GET /api/quiz/questions?category=cpp ----------
    server.Get("/api/quiz/questions", [](const httplib::Request& req, httplib::Response& res) {
        Student student;
        if (!requireLogin(req, res, student)) return;

        QuizCategory category = quizCategoryFromName(req.get_param_value("category"));
        if (category == QUIZ_INVALID) {
            sendError(res, 400, "Unknown quiz category.");
            return;
        }

        Question questions[MAX_QUESTIONS];
        int count = getQuizQuestions(category, questions, MAX_QUESTIONS);

        json out;
        out["success"]   = true;
        out["title"]     = getQuizTitle(category);
        out["questions"] = questionsToJson(questions, count);
        sendJson(res, 200, out);
    });

    // ---------- POST /api/quiz/submit ----------
    server.Post("/api/quiz/submit", [](const httplib::Request& req, httplib::Response& res) {
        Student student;
        if (!requireLogin(req, res, student)) return;

        json body = json::parse(req.body, nullptr, false);
        if (body.is_discarded() || !body.is_object()) {
            sendError(res, 400, "Invalid request.");
            return;
        }

        QuizCategory category = quizCategoryFromName(body.value("category", ""));
        if (category == QUIZ_INVALID) {
            sendError(res, 400, "Unknown quiz category.");
            return;
        }

        int answers[MAX_QUESTIONS];
        int answerCount = readAnswers(body, answers, MAX_QUESTIONS);

        Question questions[MAX_QUESTIONS];
        int questionCount = getQuizQuestions(category, questions, MAX_QUESTIONS);

        ScoreSummary summary = gradeQuiz(category, answers, answerCount);
        bool saved = saveSummary(student.rollNumber, "Quiz", getQuizTitle(category), summary);

        // A quiz shows the correct answers after submitting
        json review = json::array();
        for (int i = 0; i < questionCount; i++) {
            json item;
            item["questionId"]   = questions[i].id;
            item["yourAnswer"]   = answers[i];
            item["correctIndex"] = questions[i].correctIndex;
            item["isCorrect"]    = (answers[i] == questions[i].correctIndex);
            item["explanation"]  = questions[i].explanation;
            review.push_back(item);
        }

        json out = summaryToJson(summary);
        out["success"] = true;
        out["saved"]   = saved;
        out["title"]   = getQuizTitle(category);
        out["review"]  = review;
        sendJson(res, 200, out);
    });

    // ---------- GET /api/results ----------
    server.Get("/api/results", [](const httplib::Request& req, httplib::Response& res) {
        Student student;
        if (!requireLogin(req, res, student)) return;

        Result results[MAX_RESULTS];
        int count = loadResultsForStudent(RESULTS_FILE, student.rollNumber, results, MAX_RESULTS);

        json list = json::array();
        for (int i = count - 1; i >= 0; i--) {                // newest first
            json r;
            r["type"]       = results[i].type;
            r["title"]      = results[i].title;
            r["score"]      = results[i].score;
            r["total"]      = results[i].total;
            r["percentage"] = results[i].percentage;
            r["grade"]      = results[i].grade;
            r["status"]     = getStatus(results[i].percentage);
            r["date"]       = results[i].date;
            list.push_back(r);
        }

        json out;
        out["success"] = true;
        out["results"] = list;
        sendJson(res, 200, out);
    });

    // ---------- Serve the frontend folder (so you can also open the site from the server) ----------
    if (!server.set_mount_point("/", FRONTEND_DIR)) {
        std::cout << "WARNING: frontend folder not found at " << FRONTEND_DIR << std::endl;
        std::cout << "Run this program from inside the backend folder." << std::endl;
    }

    updateExcelFile();      // create / refresh the Excel file when the server starts

    std::cout << "=====================================================" << std::endl;
    std::cout << " Online Examination & Quiz System backend is running" << std::endl;
    std::cout << " Open on this computer: http://127.0.0.1:" << SERVER_PORT << "/login.html" << std::endl;
    std::cout << " Friends on the same Wi-Fi: http://YOUR-IPV4-ADDRESS:" << SERVER_PORT << "/login.html" << std::endl;
    std::cout << "   (find your IPv4 address with the command: ipconfig)" << std::endl;
    std::cout << " Excel file (all students): database/student_records.csv" << std::endl;
    std::cout << " Press Ctrl + C to stop the server" << std::endl;
    std::cout << "=====================================================" << std::endl;

    if (!server.listen("0.0.0.0", SERVER_PORT)) {
        std::cout << "ERROR: could not start the server. Is port " << SERVER_PORT
                  << " already in use?" << std::endl;
        return 1;
    }
    return 0;
}
