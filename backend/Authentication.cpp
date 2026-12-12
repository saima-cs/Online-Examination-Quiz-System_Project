#include "Authentication.h"

#include <cctype>
#include <mutex>
#include <random>

// ======================= Validation =======================

std::string toUpperText(const std::string& text) {
    std::string result = text;
    for (size_t i = 0; i < result.size(); i++) {
        result[i] = (char)std::toupper((unsigned char)result[i]);
    }
    return result;
}

bool isValidRollFormat(const std::string& roll) {
    if (roll.size() != 9) {
        return false;
    }

    for (int i = 0; i < 9; i++) {
        unsigned char c = (unsigned char)roll[i];

        if (i < 2 || i > 5) {              // positions 0,1 and 6,7,8 must be digits
            if (!std::isdigit(c)) {
                return false;
            }
        }
    }

    // positions 2..5 must be the letters BSCS
    return roll.substr(2, 4) == "BSCS";
}

bool isValidName(const std::string& name) {
    if (name.size() < 3 || name.size() > 50) {
        return false;
    }
    if (!std::isalpha((unsigned char)name[0])) {
        return false;
    }

    for (size_t i = 0; i < name.size(); i++) {
        unsigned char c = (unsigned char)name[i];
        bool allowed = std::isalpha(c) || c == ' ' || c == '.' || c == '\'' || c == '-';
        if (!allowed) {
            return false;
        }
    }
    return true;
}

std::string normalizeName(const std::string& name) {
    std::string result = "";
    bool lastWasSpace = true;      // true at the start, so leading spaces are skipped

    for (size_t i = 0; i < name.size(); i++) {
        unsigned char c = (unsigned char)name[i];

        if (std::isspace(c)) {
            if (!lastWasSpace) {
                result += ' ';
                lastWasSpace = true;
            }
        } else {
            result += (char)std::tolower(c);
            lastWasSpace = false;
        }
    }

    // remove one trailing space if there is one
    if (!result.empty() && result[result.size() - 1] == ' ') {
        result.erase(result.size() - 1);
    }
    return result;
}

std::string formatName(const std::string& name) {
    std::string result = normalizeName(name);      // lowercase, single spaces

    bool startOfWord = true;
    for (size_t i = 0; i < result.size(); i++) {
        if (startOfWord && std::isalpha((unsigned char)result[i])) {
            result[i] = (char)std::toupper((unsigned char)result[i]);
        }
        startOfWord = (result[i] == ' ');
    }
    return result;
}

SignupStatus validateSignup(const std::string& fullName, const std::string& rollNumber,
                            std::string& cleanName, std::string& cleanRoll) {
    cleanName = formatName(fullName);
    cleanRoll = toUpperText(rollNumber);

    // remove spaces around the roll number
    while (!cleanRoll.empty() && cleanRoll[0] == ' ') cleanRoll.erase(0, 1);
    while (!cleanRoll.empty() && cleanRoll[cleanRoll.size() - 1] == ' ') cleanRoll.erase(cleanRoll.size() - 1);

    if (cleanName.empty() || cleanRoll.empty()) {
        return SIGNUP_EMPTY_FIELDS;
    }
    if (!isValidName(cleanName)) {
        return SIGNUP_BAD_NAME;
    }
    if (!isValidRollFormat(cleanRoll)) {
        return SIGNUP_BAD_ROLL_FORMAT;
    }
    return SIGNUP_OK;
}

std::string signupMessage(SignupStatus status) {
    switch (status) {
        case SIGNUP_OK:
            return "Account created successfully. Please log in.";
        case SIGNUP_EMPTY_FIELDS:
            return "Please enter both your full name and roll number.";
        case SIGNUP_BAD_NAME:
            return "Invalid name. Use letters only (3 to 50 characters).";
        case SIGNUP_BAD_ROLL_FORMAT:
            return "Invalid roll number format. Example: 26BSCS001";
        case SIGNUP_ROLL_EXISTS:
            return "This roll number is already registered. Please log in.";
        case SIGNUP_SAVE_FAILED:
            return "Could not save your account. Please try again.";
        default:
            return "Unknown sign-up error.";
    }
}

// remove spaces at the start and end
static std::string trimText(const std::string& text) {
    size_t start = 0;
    size_t end = text.size();
    while (start < end && std::isspace((unsigned char)text[start])) start++;
    while (end > start && std::isspace((unsigned char)text[end - 1])) end--;
    return text.substr(start, end - start);
}

static bool looksLikeEmail(const std::string& email) {
    if (email.size() < 6 || email.size() > 60) {
        return false;
    }

    int atCount = 0;
    size_t atPosition = 0;
    for (size_t i = 0; i < email.size(); i++) {
        unsigned char c = (unsigned char)email[i];
        bool allowed = std::isalnum(c) || c == '.' || c == '_' || c == '-' || c == '+' || c == '@';
        if (!allowed) {
            return false;                        // spaces, commas, | and so on are not allowed
        }
        if (c == '@') {
            atCount++;
            atPosition = i;
        }
    }
    if (atCount != 1 || atPosition == 0) {
        return false;
    }

    std::string domain = email.substr(atPosition + 1);
    size_t dot = domain.find('.');
    return dot != std::string::npos && dot > 0 && domain[domain.size() - 1] != '.';
}

ProfileStatus validateProfile(int semester, std::string& section, std::string& email) {
    if (semester < 1 || semester > 8) {
        return PROFILE_BAD_SEMESTER;
    }

    section = toUpperText(trimText(section));
    if (section.empty() || section.size() > 10) {
        return PROFILE_BAD_SECTION;
    }
    for (size_t i = 0; i < section.size(); i++) {
        if (!std::isalnum((unsigned char)section[i])) {
            return PROFILE_BAD_SECTION;
        }
    }

    email = trimText(email);
    for (size_t i = 0; i < email.size(); i++) {
        email[i] = (char)std::tolower((unsigned char)email[i]);
    }
    if (!looksLikeEmail(email)) {
        return PROFILE_BAD_EMAIL;
    }
    return PROFILE_OK;
}

std::string profileMessage(ProfileStatus status) {
    switch (status) {
        case PROFILE_OK:
            return "Profile saved.";
        case PROFILE_BAD_SEMESTER:
            return "Please choose a semester from 1 to 8.";
        case PROFILE_BAD_SECTION:
            return "Invalid section. Use letters or numbers only, for example A.";
        case PROFILE_BAD_EMAIL:
            return "Invalid email address. Example: name@gmail.com";
        default:
            return "Invalid profile details.";
    }
}

AuthStatus authenticate(const std::string& fullName, const std::string& rollNumber,
                        const Student students[], int studentCount, Student& found) {
    std::string name = normalizeName(fullName);
    std::string roll = toUpperText(rollNumber);

    // remove spaces around the roll number
    while (!roll.empty() && roll[0] == ' ') roll.erase(0, 1);
    while (!roll.empty() && roll[roll.size() - 1] == ' ') roll.erase(roll.size() - 1);

    if (name.empty() || roll.empty()) {
        return AUTH_EMPTY_FIELDS;
    }
    if (!isValidName(name)) {
        return AUTH_BAD_NAME;
    }
    if (!isValidRollFormat(roll)) {
        return AUTH_BAD_ROLL_FORMAT;
    }

    int index = findStudentByRoll(students, studentCount, roll);
    if (index == -1) {
        return AUTH_NOT_FOUND;
    }
    if (normalizeName(students[index].fullName) != name) {
        return AUTH_NAME_MISMATCH;
    }

    found = students[index];
    return AUTH_OK;
}

std::string authMessage(AuthStatus status) {
    switch (status) {
        case AUTH_OK:
            return "Login successful.";
        case AUTH_EMPTY_FIELDS:
            return "Please enter both your full name and roll number.";
        case AUTH_BAD_NAME:
            return "Invalid name. Use letters only (minimum 3 characters).";
        case AUTH_BAD_ROLL_FORMAT:
            return "Invalid roll number format. Example: 26BSCS001";
        case AUTH_NOT_FOUND:
            return "This roll number is not registered.";
        case AUTH_NAME_MISMATCH:
            return "The name does not match this roll number.";
        default:
            return "Unknown login error.";
    }
}

// ======================= Sessions =======================

const int MAX_SESSIONS = 200;

struct Session {
    std::string token;
    std::string rollNumber;
    bool        active;
};

static Session    sessions[MAX_SESSIONS];
static int        nextSlot = 0;
static std::mutex sessionMutex;   // the server handles requests on several threads

static std::string makeToken() {
    static std::random_device device;
    static std::mt19937_64 generator(device());
    const char* digits = "0123456789abcdef";

    std::string token = "";
    for (int i = 0; i < 32; i++) {
        token += digits[generator() % 16];
    }
    return token;
}

std::string createSession(const std::string& rollNumber) {
    std::lock_guard<std::mutex> lock(sessionMutex);

    // one active session per student: remove the old one first
    for (int i = 0; i < MAX_SESSIONS; i++) {
        if (sessions[i].active && sessions[i].rollNumber == rollNumber) {
            sessions[i].active = false;
        }
    }

    std::string token = makeToken();
    sessions[nextSlot].token      = token;
    sessions[nextSlot].rollNumber = rollNumber;
    sessions[nextSlot].active     = true;
    nextSlot = (nextSlot + 1) % MAX_SESSIONS;   // reuse the oldest slot when full
    return token;
}

bool getSessionRoll(const std::string& token, std::string& rollNumber) {
    if (token.empty()) {
        return false;
    }

    std::lock_guard<std::mutex> lock(sessionMutex);
    for (int i = 0; i < MAX_SESSIONS; i++) {
        if (sessions[i].active && sessions[i].token == token) {
            rollNumber = sessions[i].rollNumber;
            return true;
        }
    }
    return false;
}

void removeSession(const std::string& token) {
    std::lock_guard<std::mutex> lock(sessionMutex);
    for (int i = 0; i < MAX_SESSIONS; i++) {
        if (sessions[i].active && sessions[i].token == token) {
            sessions[i].active = false;
        }
    }
}
