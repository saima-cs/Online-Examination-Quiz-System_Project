#ifndef STUDENT_H
#define STUDENT_H

#include <string>

const int MAX_STUDENTS = 300;

// One student record (one line of database/students.txt)
struct Student {
    std::string rollNumber;
    std::string fullName;
    std::string program;
    int         semester;
    std::string section;
    std::string email;
};

// Split a line like "a|b|c" into parts[]. Returns how many parts were found.
int splitLine(const std::string& line, char separator, std::string parts[], int maxParts);

// Read all students from the file into the array. Returns how many were loaded.
int loadStudents(const std::string& path, Student students[], int maxCount);

// Result of adding a new student to the file
enum AddStudentResult {
    ADD_OK,
    ADD_ALREADY_EXISTS,      // this roll number is already registered
    ADD_FILE_ERROR           // the file could not be written (or it is full)
};

// Add one new student at the end of students.txt (used by Sign Up).
// Unknown values are saved as "-" (semester, section, email).
AddStudentResult addStudent(const std::string& path, const Student& student);

// Change the semester, section and email of one student in students.txt.
// Returns false if the student was not found or the file could not be written.
bool updateStudentProfile(const std::string& path, const std::string& rollNumber,
                          int semester, const std::string& section, const std::string& email);

// Search the array by roll number. Returns the index, or -1 if not found.
int findStudentByRoll(const Student students[], int count, const std::string& rollNumber);

#endif
