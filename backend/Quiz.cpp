#include "Quiz.h"

static const int QUIZ_COUNT = 5;

static const Question CPP_QUIZ[QUIZ_COUNT] = {
    { 1, "Which symbol ends a statement in C++?",
      { ":", ";", ".", "," }, 1,
      "Every C++ statement ends with a semicolon." },

    { 2, "Which keyword makes a variable constant?",
      { "var", "let", "const", "final" }, 2,
      "const stops the value from being changed." },

    { 3, "What return type does a function have when it returns nothing?",
      { "void", "null", "empty", "none" }, 0,
      "void means no value is returned." },

    { 4, "What does cout << 10 % 3; print?",
      { "3", "0", "3.33", "1" }, 3,
      "% gives the remainder: 10 divided by 3 leaves 1." },

    { 5, "Which feature groups different variables into one user-defined type?",
      { "loop", "struct", "switch", "comment" }, 1,
      "A struct holds several related variables together." }
};

static const Question WEB_QUIZ[QUIZ_COUNT] = {
    { 1, "What does HTML stand for?",
      { "Hyper Text Markup Language", "High Tech Modern Language",
        "Hyper Transfer Markup Logic", "Home Tool Markup Language" }, 0,
      "HTML = Hyper Text Markup Language." },

    { 2, "Which CSS property changes the text color?",
      { "font-color", "text-style", "color", "background" }, 2,
      "The color property sets the text color." },

    { 3, "Which tag is used to link an external JavaScript file?",
      { "<link>", "<script>", "<style>", "<js>" }, 1,
      "<script src=\"file.js\"></script> loads a JavaScript file." },

    { 4, "Which method finds an HTML element by its id?",
      { "document.getId()", "document.findElement()",
        "document.selectId()", "document.getElementById()" }, 3,
      "document.getElementById('name') returns the element." },

    { 5, "Which CSS property adds space INSIDE an element, between content and border?",
      { "padding", "margin", "border", "outline" }, 0,
      "padding is inside the border; margin is outside." }
};

static const Question GENERAL_QUIZ[QUIZ_COUNT] = {
    { 1, "Which part is called the brain of the computer?",
      { "RAM", "CPU", "Hard disk", "Monitor" }, 1,
      "The CPU processes instructions." },

    { 2, "Which memory loses its data when the power is off?",
      { "RAM", "ROM", "SSD", "DVD" }, 0,
      "RAM is volatile memory." },

    { 3, "How many bits are in one byte?",
      { "4", "16", "8", "2" }, 2,
      "1 byte = 8 bits." },

    { 4, "Which of these is an operating system?",
      { "Chrome", "Python", "Excel", "Linux" }, 3,
      "Linux is an operating system; the others are applications or languages." },

    { 5, "What does WWW stand for?",
      { "World Wide Web", "World Web Window", "Wide World Web", "Web World Wire" }, 0,
      "WWW = World Wide Web." }
};

QuizCategory quizCategoryFromName(const std::string& name) {
    if (name == "cpp") {
        return QUIZ_CPP;
    } else if (name == "web") {
        return QUIZ_WEB;
    } else if (name == "general") {
        return QUIZ_GENERAL;
    }
    return QUIZ_INVALID;
}

std::string getQuizTitle(QuizCategory category) {
    switch (category) {
        case QUIZ_CPP:
            return "C++ Basics Quiz";
        case QUIZ_WEB:
            return "Web Basics Quiz (HTML, CSS, JS)";
        case QUIZ_GENERAL:
            return "General IT Quiz";
        default:
            return "Unknown Quiz";
    }
}

// Returns a pointer to the question array of a category (or nullptr)
static const Question* pickQuestions(QuizCategory category) {
    switch (category) {
        case QUIZ_CPP:     return CPP_QUIZ;
        case QUIZ_WEB:     return WEB_QUIZ;
        case QUIZ_GENERAL: return GENERAL_QUIZ;
        default:           return nullptr;
    }
}

int getQuizQuestions(QuizCategory category, Question questions[], int maxCount) {
    const Question* source = pickQuestions(category);
    if (source == nullptr) {
        return 0;
    }

    int count = 0;
    for (int i = 0; i < QUIZ_COUNT && i < maxCount; i++) {
        questions[i] = source[i];
        count++;
    }
    return count;
}

ScoreSummary gradeQuiz(QuizCategory category, const int answers[], int answerCount) {
    const Question* source = pickQuestions(category);
    if (source == nullptr) {
        ScoreSummary empty = { 0, 0, 0, 0, 0, "F", "Fail" };
        return empty;
    }
    return calculateScore(source, QUIZ_COUNT, answers, answerCount, QUIZ_MARKS_PER_QUESTION);
}
