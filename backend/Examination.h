#ifndef EXAMINATION_H
#define EXAMINATION_H

#include <string>

const int MAX_QUESTIONS = 20;

// One multiple-choice question (also used by the Quiz module)
struct Question {
    int         id;
    std::string text;
    std::string options[4];
    int         correctIndex;     // 0..3
    std::string explanation;
};

// The score after checking the answers (used by Exam and Quiz)
struct ScoreSummary {
    int         correct;          // number of right answers
    int         totalQuestions;
    int         marks;            // marks obtained
    int         totalMarks;
    int         percentage;
    std::string grade;
    std::string status;           // Pass / Fail
};

// ----- Exam settings -----
const int EXAM_DURATION_MINUTES   = 15;
const int EXAM_MARKS_PER_QUESTION = 2;

// Exam subjects. Every subject has its own bank of 50 questions.
enum ExamSubject {
    SUBJECT_INVALID = 0,
    SUBJECT_ICT     = 1,      // Application of ICT
    SUBJECT_ENGLISH = 2,      // Functional English
    SUBJECT_PROGRAMMING = 3,  // Programming Fundamentals (C++)
    SUBJECT_PHYSICS = 4,      // Applied Physics
    SUBJECT_ISLAMIC = 5       // Islamic Studies
};

// "ict", "english", "programming", "physics", "islamic" -> the subject, anything else -> SUBJECT_INVALID
ExamSubject examSubjectFromName(const std::string& name);

// The question bank of each subject has 50 questions: ids 1-20 Easy, 21-40 Medium, 41-50 Hard.
// Every exam paper picks 10 RANDOM questions from the bank: 4 easy + 4 medium + 2 hard.
const int EXAM_BANK_SIZE          = 50;
const int EXAM_EASY_COUNT         = 4;
const int EXAM_MEDIUM_COUNT       = 4;
const int EXAM_HARD_COUNT         = 2;
const int EXAM_QUESTIONS_PER_PAPER = EXAM_EASY_COUNT + EXAM_MEDIUM_COUNT + EXAM_HARD_COUNT;

std::string getExamTitle(ExamSubject subject);

// "Easy", "Medium" or "Hard" for a question id of the bank
std::string getQuestionDifficulty(int questionId);

// Give the student an exam paper.
//  - If the student already has a running paper for this subject (not finished, time not over), the SAME paper is returned.
//  - Otherwise 10 new random questions are chosen and remembered for this student.
// Fills questions[] and remainingSeconds. Returns how many questions are in the paper.
int startExamPaper(const std::string& rollNumber, ExamSubject subject,
                   Question questions[], int maxCount, int& remainingSeconds);

// Mark the student's current paper with the given answers.
// answers[i] = chosen option (0..3) or -1 if the question was not answered.
// Returns false if the student has no running paper. The paper is closed after marking.
bool gradeExamPaper(const std::string& rollNumber, ExamSubject subject,
                    const int answers[], int answerCount, ScoreSummary& summary);

// Compare student answers with the correct answers (also used by the Quiz module)
ScoreSummary calculateScore(const Question questions[], int questionCount,
                            const int answers[], int answerCount, int marksPerQuestion);

#endif
