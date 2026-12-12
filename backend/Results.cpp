#include "Results.h"
#include "Student.h"      // for splitLine()

#include <cstdio>
#include <cstdlib>
#include <ctime>
#include <fstream>
#include <mutex>

static std::mutex resultsMutex;   // only one thread may use the file at a time

std::string calculateGrade(int percentage) {
    switch (percentage / 10) {
        case 10:
        case 9:
            return "A+";
        case 8:
            return "A";
        case 7:
            return "B";
        case 6:
            return "C";
        case 5:
            return "D";
        default:
            return "F";
    }
}

std::string getStatus(int percentage) {
    if (percentage >= 50) {
        return "Pass";
    } else {
        return "Fail";
    }
}

std::string currentDateTime() {
    std::time_t now = std::time(nullptr);
    char buffer[32];
    std::strftime(buffer, sizeof(buffer), "%Y-%m-%d %H:%M", std::localtime(&now));
    return std::string(buffer);
}

bool saveResult(const std::string& path, const Result& result) {
    std::lock_guard<std::mutex> lock(resultsMutex);

    std::ofstream file(path, std::ios::app);     // app = add at the end
    if (!file.is_open()) {
        return false;
    }

    file << result.rollNumber << "|"
         << result.type       << "|"
         << result.title      << "|"
         << result.score      << "|"
         << result.total      << "|"
         << result.percentage << "|"
         << result.grade      << "|"
         << result.date       << "\n";
    return true;
}

int loadResultsForStudent(const std::string& path, const std::string& rollNumber,
                          Result results[], int maxCount) {
    std::lock_guard<std::mutex> lock(resultsMutex);

    std::ifstream file(path);
    if (!file.is_open()) {
        return 0;
    }

    int count = 0;
    std::string line;

    while (std::getline(file, line) && count < maxCount) {
        if (!line.empty() && line[line.size() - 1] == '\r') {
            line.erase(line.size() - 1);
        }
        if (line.empty() || line[0] == '#') {
            continue;
        }

        std::string parts[8];
        int found = splitLine(line, '|', parts, 8);

        if (found == 8 && parts[0] == rollNumber) {
            results[count].rollNumber = parts[0];
            results[count].type       = parts[1];
            results[count].title      = parts[2];
            results[count].score      = std::atoi(parts[3].c_str());
            results[count].total      = std::atoi(parts[4].c_str());
            results[count].percentage = std::atoi(parts[5].c_str());
            results[count].grade      = parts[6];
            results[count].date       = parts[7];
            count++;
        }
    }
    return count;
}

// ======================= Excel (CSV) export =======================

static std::mutex csvMutex;

// A CSV field that contains a comma, a quote or a line break must be put in quotes
static std::string csvField(const std::string& value) {
    bool needsQuotes = false;
    for (size_t i = 0; i < value.size(); i++) {
        if (value[i] == ',' || value[i] == '"' || value[i] == '\n' || value[i] == '\r') {
            needsQuotes = true;
        }
    }
    if (!needsQuotes) {
        return value;
    }

    std::string result = "\"";
    for (size_t i = 0; i < value.size(); i++) {
        if (value[i] == '"') {
            result += "\"\"";          // a quote inside a quoted field is doubled
        } else {
            result += value[i];
        }
    }
    result += "\"";
    return result;
}

bool exportRecordsToCsv(const std::string& studentsPath, const std::string& resultsPath,
                        const std::string& csvPath) {
    std::lock_guard<std::mutex> lock(csvMutex);

    Student students[MAX_STUDENTS];
    int studentCount = loadStudents(studentsPath, students, MAX_STUDENTS);

    // Write a temporary file first, then replace the real file with it
    std::string tempPath = csvPath + ".tmp";
    {
        std::ofstream out(tempPath, std::ios::binary | std::ios::trunc);
        if (!out.is_open()) {
            return false;
        }

        out << "\xEF\xBB\xBF";        // marker so that Excel reads the file correctly
        out << "Roll Number,Full Name,Program,Semester,Section,Email,"
            << "Type,Title,Marks Obtained,Total Marks,Percentage (%),Grade,Status,Date,Time\n";

        Result results[MAX_RESULTS];
        for (int i = 0; i < studentCount; i++) {
            std::string semester = "-";
            if (students[i].semester > 0) {
                semester = std::to_string(students[i].semester);
            }

            std::string studentColumns = csvField(students[i].rollNumber) + ","
                                       + csvField(students[i].fullName)   + ","
                                       + csvField(students[i].program)    + ","
                                       + csvField(semester)               + ","
                                       + csvField(students[i].section)    + ","
                                       + csvField(students[i].email);

            int resultCount = loadResultsForStudent(resultsPath, students[i].rollNumber, results, MAX_RESULTS);

            if (resultCount == 0) {
                out << studentColumns << ",,,,,,,,,\n";         // no attempts yet
            }
            for (int k = 0; k < resultCount; k++) {
                // "2026-12-10 14:18" -> date "2026-12-10" and time "14:18"
                std::string dateText = results[k].date;
                std::string timeText = "";
                size_t space = dateText.find(' ');
                if (space != std::string::npos) {
                    timeText = dateText.substr(space + 1);
                    dateText = dateText.substr(0, space);
                }

                out << studentColumns                     << ","
                    << csvField(results[k].type)          << ","
                    << csvField(results[k].title)         << ","
                    << results[k].score                   << ","
                    << results[k].total                   << ","
                    << results[k].percentage              << ","
                    << csvField(results[k].grade)         << ","
                    << getStatus(results[k].percentage)   << ","
                    << csvField(dateText)                 << ","
                    << csvField(timeText)                 << "\n";
            }
        }

        out.flush();
        if (!out.good()) {
            out.close();
            std::remove(tempPath.c_str());
            return false;
        }
    }

    // On Windows rename() does not replace an existing file, so remove the old one first.
    // This fails (and we return false) while the file is open in Excel.
    std::remove(csvPath.c_str());
    if (std::rename(tempPath.c_str(), csvPath.c_str()) != 0) {
        std::remove(tempPath.c_str());
        return false;
    }
    return true;
}
