// ===== Online Quiz page logic =====

const chooseScreen = document.getElementById("chooseScreen");
const quizScreen   = document.getElementById("quizScreen");
const resultScreen = document.getElementById("resultScreen");
const chooseMessage = document.getElementById("chooseMessage");

const prevBtn   = document.getElementById("prevBtn");
const nextBtn   = document.getElementById("nextBtn");
const submitBtn = document.getElementById("submitBtn");

const LETTERS = ["A", "B", "C", "D"];

let category     = "";
let questions    = [];
let answers      = [];
let currentIndex = 0;
let quizRunning  = false;

// ---------- Choose a category ----------
document.querySelectorAll(".choose-card").forEach(function (card) {
  card.addEventListener("click", function () {
    startQuiz(card.dataset.category);
  });
});

async function startQuiz(selectedCategory) {
  chooseMessage.textContent = "Loading...";
  chooseMessage.className = "form-message";

  const result = await apiRequest("/api/quiz/questions?category=" + encodeURIComponent(selectedCategory));

  if (!result.ok || !result.data.success) {
    showMessage(chooseMessage, result.data.message || "Could not load the quiz.", "error");
    return;
  }

  category = selectedCategory;
  questions = result.data.questions;
  answers = [];
  for (let i = 0; i < questions.length; i++) {
    answers.push(-1);
  }
  currentIndex = 0;
  quizRunning = true;

  document.getElementById("quizTitle").textContent = result.data.title;
  chooseMessage.textContent = "";
  chooseScreen.classList.add("hidden");
  resultScreen.classList.add("hidden");
  quizScreen.classList.remove("hidden");
  submitBtn.disabled = false;

  showQuestion();
}

// ---------- Showing a question ----------
function showQuestion() {
  const q = questions[currentIndex];

  document.getElementById("questionNumber").textContent =
    "Question " + (currentIndex + 1) + " of " + questions.length;
  document.getElementById("questionText").textContent = q.text;
  document.getElementById("quizCounter").textContent = (currentIndex + 1) + " / " + questions.length;

  const box = document.getElementById("optionsBox");
  box.innerHTML = "";

  for (let i = 0; i < q.options.length; i++) {
    const button = document.createElement("button");
    button.type = "button";
    button.className = "option" + (answers[currentIndex] === i ? " selected" : "");

    button.appendChild(createElement("span", "letter", LETTERS[i] + "."));
    button.appendChild(document.createTextNode(q.options[i]));

    button.addEventListener("click", function () {
      answers[currentIndex] = i;
      showQuestion();
    });
    box.appendChild(button);
  }

  prevBtn.disabled = (currentIndex === 0);
  const isLast = (currentIndex === questions.length - 1);
  nextBtn.classList.toggle("hidden", isLast);
  submitBtn.classList.toggle("hidden", !isLast);

  const answered = answers.filter(function (a) { return a !== -1; }).length;
  document.getElementById("progressFill").style.width =
    Math.round((answered / questions.length) * 100) + "%";
}

prevBtn.addEventListener("click", function () {
  if (currentIndex > 0) {
    currentIndex--;
    showQuestion();
  }
});

nextBtn.addEventListener("click", function () {
  if (currentIndex < questions.length - 1) {
    currentIndex++;
    showQuestion();
  }
});

// ---------- Submit ----------
submitBtn.addEventListener("click", async function () {
  const unanswered = answers.filter(function (a) { return a === -1; }).length;
  if (unanswered > 0 && !confirm("You have " + unanswered + " unanswered question(s). Submit anyway?")) {
    return;
  }

  submitBtn.disabled = true;

  const result = await apiRequest("/api/quiz/submit", {
    method: "POST",
    body: { category: category, answers: answers }
  });

  if (!result.ok || !result.data.success) {
    submitBtn.disabled = false;
    alert(result.data.message || "Could not submit the quiz. Please try again.");
    return;
  }

  quizRunning = false;
  showResult(result.data);
});

// ---------- Result and answer review ----------
function showResult(data) {
  quizScreen.classList.add("hidden");
  resultScreen.classList.remove("hidden");

  document.getElementById("resultPercent").textContent = data.percentage + "%";
  document.getElementById("resultGrade").textContent = "Grade " + data.grade;
  document.getElementById("resultTitle").textContent = data.title;
  document.getElementById("resultMarks").textContent = "Marks: " + data.marks + " / " + data.totalMarks;
  document.getElementById("resultCorrect").textContent =
    "Correct answers: " + data.correct + " out of " + data.totalQuestions;
  document.getElementById("resultSaved").textContent =
    data.saved ? "Your result has been saved." : "Warning: the result could not be saved.";

  const list = document.getElementById("reviewList");
  list.innerHTML = "";

  for (let i = 0; i < data.review.length; i++) {
    const item = data.review[i];
    const q = questions[i];

    const box = createElement("div", "review-item" + (item.isCorrect ? " correct" : ""));
    box.appendChild(createElement("h4", "", (i + 1) + ". " + q.text));

    const yourText = item.yourAnswer === -1 ? "Not answered" : LETTERS[item.yourAnswer] + ". " + q.options[item.yourAnswer];
    box.appendChild(createElement("p", "", (item.isCorrect ? "✔ " : "✘ ") + "Your answer: " + yourText));

    if (!item.isCorrect) {
      box.appendChild(createElement("p", "", "Correct answer: " + LETTERS[item.correctIndex] + ". " + q.options[item.correctIndex]));
    }
    box.appendChild(createElement("p", "", "💡 " + item.explanation));
    list.appendChild(box);
  }
}

document.getElementById("againBtn").addEventListener("click", function () {
  resultScreen.classList.add("hidden");
  chooseScreen.classList.remove("hidden");
});
