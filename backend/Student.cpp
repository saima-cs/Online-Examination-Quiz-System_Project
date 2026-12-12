#include "Student.h"

#include <cstdlib>
#include <fstream>
#include <mutex>

// Only one thread may read or write students.txt at a time
static std::mutex studentFileMutex;

int splitLine(const std::string& line, char separator, std::string parts[], int maxParts) {
    int count = 0;
    std::string current = "";

    for (size_t i = 0; i < line.size(); i++) {
        if (line[i] == separator) {
            if (count < maxParts) {
                parts[count] = current;
                count++;
            }
            current = "";
        } else {
            current += line[i];
        }
    }

    // the last part (after the final separator)
    if (count < maxParts) {
        parts[count] = current;
        count++;
    }
    return count;
}

static int loadStudentsUnlocked(const std::string& path, Student students[], int maxCount) {
    std::ifstream file(path);
    if (!file.is_open()) {
        return 0;
    }

    int count = 0;
    std::string line;

    while (std::getline(file, line) && count < maxCount) {
        // remove the Windows line ending if present
        if (!line.empty() && line[line.size() - 1] == '\r') {
            line.erase(line.size() - 1);
        }

        // skip empty lines and comment lines
        if (line.empty() || line[0] == '#') {
            continue;
        }

        std::string parts[6];
        int found = splitLine(line, '|', parts, 6);

        if (found == 6) {
            students[count].rollNumber = parts[0];
            students[count].fullName   = parts[1];
            students[count].program    = parts[2];
            students[count].semester   = std::atoi(parts[3].c_str());
            students[count].section    = parts[4];
            students[count].email      = parts[5];
            count++;
        }
    }
    return count;
}

int loadStudents(const std::string& path, Student students[], int maxCount) {
    std::lock_guard<std::mutex> lock(studentFileMutex);
    return loadStudentsUnlocked(path, students, maxCount);
}

AddStudentResult addStudent(const std::string& path, const Student& student) {
    std::lock_guard<std::mutex> lock(studentFileMutex);

    // 1) is the roll number already registered?
    Student existing[MAX_STUDENTS];
    int count = loadStudentsUnlocked(path, existing, MAX_STUDENTS);

    if (findStudentByRoll(existing, count, student.rollNumber) != -1) {
        return ADD_ALREADY_EXISTS;
    }
    if (count >= MAX_STUDENTS) {
        return ADD_FILE_ERROR;
    }

    // 2) if the last line of the file has no line ending, add one first
    bool needNewLine = false;
    {
        std::ifstream check(path, std::ios::binary);
        if (check.is_open()) {
            check.seekg(0, std::ios::end);
            if (check.tellg() > 0) {
                check.seekg(-1, std::ios::end);
                char last = '\n';
                check.get(last);
                needNewLine = (last != '\n');
            }
        }
    }

    // 3) write the new line
    std::ofstream file(path, std::ios::app);
    if (!file.is_open()) {
        return ADD_FILE_ERROR;
    }
    if (needNewLine) {
        file << "\n";
    }

    file << student.rollNumber << "|"
         << student.fullName   << "|"
         << student.program    << "|";
    if (student.semester > 0) {
        file << student.semester;
    } else {
        file << "-";
    }
    file << "|" << (student.section.empty() ? "-" : student.section)
         << "|" << (student.email.empty()   ? "-" : student.email)
         << "\n";

    return file.good() ? ADD_OK : ADD_FILE_ERROR;
}

bool updateStudentProfile(const std::string& path, const std::string& rollNumber,
                          int semester, const std::string& section, const std::string& email) {
    std::lock_guard<std::mutex> lock(studentFileMutex);

    // 1) read every line of the file (comments too) into an array
    const int MAX_LINES = MAX_STUDENTS + 50;
    std::string lines[MAX_LINES];
    int lineCount = 0;
    {
        std::ifstream in(path);
        if (!in.is_open()) {
            return false;
        }
        std::string line;
        while (std::getline(in, line)) {
            if (lineCount >= MAX_LINES) {
                return false;
            }
            if (!line.empty() && line[line.size() - 1] == '\r') {
                line.erase(line.size() - 1);
            }
            lines[lineCount] = line;
            lineCount++;
        }
    }

    // 2) find the student's line and replace it
    bool found = false;
    for (int i = 0; i < lineCount; i++) {
        if (lines[i].empty() || lines[i][0] == '#') {
            continue;
        }

        std::string parts[6];
        int partCount = splitLine(lines[i], '|', parts, 6);

        if (partCount == 6 && parts[0] == rollNumber) {
            lines[i] = parts[0] + "|" + parts[1] + "|" + parts[2] + "|"
                     + std::to_string(semester) + "|" + section + "|" + email;
            found = true;
        }
    }
    if (!found) {
        return false;
    }

    // 3) write all lines back
    std::ofstream out(path, std::ios::trunc);
    if (!out.is_open()) {
        return false;
    }
    for (int i = 0; i < lineCount; i++) {
        out << lines[i] << "\n";
    }
    return out.good();
}

int findStudentByRoll(const Student students[], int count, const std::string& rollNumber) {
    for (int i = 0; i < count; i++) {
        if (students[i].rollNumber == rollNumber) {
            return i;
        }
    }
    return -1;
}
