#ifndef RESULTS_H
#define RESULTS_H

#include <string>

const int MAX_RESULTS = 200;

// One saved result (one line of database/results.txt)
struct Result {
    std::string rollNumber;
    std::string type;        // "Exam" or "Quiz"
    std::string title;
    int         score;       // marks obtained
    int         total;       // total marks
    int         percentage;
    std::string grade;
    std::string date;
};

// Convert a percentage into a grade (uses a switch statement)
std::string calculateGrade(int percentage);

// "Pass" or "Fail"
std::string getStatus(int percentage);

// Current date and time as text, e.g. 2026-12-09 14:30
std::string currentDateTime();

// Add one result at the end of the file. Returns true if saved.
bool saveResult(const std::string& path, const Result& result);

// Load the results of ONE student. Returns how many were found.
int loadResultsForStudent(const std::string& path, const std::string& rollNumber,
                          Result results[], int maxCount);

// Rebuild the Excel-compatible file (CSV) with the record of EVERY student:
// student details + every exam / quiz result (marks, grade, date and time).
// Students without any result get one row with empty result columns.
bool exportRecordsToCsv(const std::string& studentsPath, const std::string& resultsPath,
                        const std::string& csvPath);

#endif
