#ifndef AUTHENTICATION_H
#define AUTHENTICATION_H

#include <string>
#include "Student.h"

// Possible results of a login attempt
enum AuthStatus {
    AUTH_OK,
    AUTH_EMPTY_FIELDS,
    AUTH_BAD_NAME,
    AUTH_BAD_ROLL_FORMAT,
    AUTH_NOT_FOUND,
    AUTH_NAME_MISMATCH
};

// Roll number must look like 26BSCS001 (2 digits + BSCS + 3 digits)
bool isValidRollFormat(const std::string& roll);

// Name: at least 3 characters, letters/spaces/. ' - only
bool isValidName(const std::string& name);

// Remove extra spaces and make lowercase (so "ali  KHAN" == "Ali Khan")
std::string normalizeName(const std::string& name);

// Convert text to capital letters
std::string toUpperText(const std::string& text);

// Check name + roll number against the student array.
// If everything is correct, "found" is filled with that student.
AuthStatus authenticate(const std::string& fullName, const std::string& rollNumber,
                        const Student students[], int studentCount, Student& found);

// Human readable message for a status (uses a switch statement)
std::string authMessage(AuthStatus status);

// ----- Sign up (a new student registers his / her name and roll number) -----
enum SignupStatus {
    SIGNUP_OK,
    SIGNUP_EMPTY_FIELDS,
    SIGNUP_BAD_NAME,
    SIGNUP_BAD_ROLL_FORMAT,
    SIGNUP_ROLL_EXISTS,
    SIGNUP_SAVE_FAILED
};

// Remove extra spaces and capitalise every word: "ali   KHAN" -> "Ali Khan"
std::string formatName(const std::string& name);

// Check the sign-up form. On success cleanName and cleanRoll hold the tidy values.
SignupStatus validateSignup(const std::string& fullName, const std::string& rollNumber,
                            std::string& cleanName, std::string& cleanRoll);

// Human readable message for a sign-up status (uses a switch statement)
std::string signupMessage(SignupStatus status);

// ----- Profile details (semester, section, email) -----
enum ProfileStatus {
    PROFILE_OK,
    PROFILE_BAD_SEMESTER,
    PROFILE_BAD_SECTION,
    PROFILE_BAD_EMAIL
};

// Semester 1-8, section = letters/digits (1-10 characters), email must look like name@site.com.
// section is made UPPERCASE and email lowercase (extra spaces removed).
ProfileStatus validateProfile(int semester, std::string& section, std::string& email);

std::string profileMessage(ProfileStatus status);

// ----- Login sessions (kept in memory while the server runs) -----
std::string createSession(const std::string& rollNumber);               // returns a token
bool        getSessionRoll(const std::string& token, std::string& rollNumber);
void        removeSession(const std::string& token);

#endif
