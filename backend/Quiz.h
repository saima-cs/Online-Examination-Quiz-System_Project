#ifndef QUIZ_H
#define QUIZ_H

#include <string>
#include "Examination.h"     // Question and ScoreSummary are shared

const int QUIZ_MARKS_PER_QUESTION = 2;

// Quiz categories
enum QuizCategory {
    QUIZ_INVALID = 0,
    QUIZ_CPP     = 1,
    QUIZ_WEB     = 2,
    QUIZ_GENERAL = 3
};

// "cpp" -> QUIZ_CPP, "web" -> QUIZ_WEB, "general" -> QUIZ_GENERAL, anything else -> QUIZ_INVALID
QuizCategory quizCategoryFromName(const std::string& name);

std::string getQuizTitle(QuizCategory category);

// Fill questions[] for a category. Returns how many questions there are (0 if invalid).
int getQuizQuestions(QuizCategory category, Question questions[], int maxCount);

// Mark a quiz
ScoreSummary gradeQuiz(QuizCategory category, const int answers[], int answerCount);

#endif
