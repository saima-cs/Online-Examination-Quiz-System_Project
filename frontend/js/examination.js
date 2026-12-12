// ===== Examination page logic =====

const subjectScreen = document.getElementById("subjectScreen");
const startScreen  = document.getElementById("startScreen");
const examScreen   = document.getElementById("examScreen");
const resultScreen = document.getElementById("resultScreen");
const startBtn     = document.getElementById("startBtn");
const startMessage = document.getElementById("startMessage");

const prevBtn   = document.getElementById("prevBtn");
const nextBtn   = document.getElementById("nextBtn");
const submitBtn = document.getElementById("submitBtn");

const LETTERS = ["A", "B", "C", "D"];

let subject       = "";     // "ict" or "english"
let questions     = [];     // questions from the backend
let answers       = [];     // chosen option for each question (-1 = not answered)
let currentIndex  = 0;
let secondsLeft   = 0;
let timerId       = null;
let examRunning   = false;

// ---------- Choose a subject ----------
document.querySelectorAll(".choose-card").forEach(function (card) {
  card.addEventListener("click", function () {
    subject = card.dataset.subject;
    document.getElementById("startTitle").textContent = "📝 Examination";
    document.getElementById("startSubtitle").textContent = card.dataset.title;
    startMessage.textContent = "";
    startBtn.disabled = false;
    subjectScreen.classList.add("hidden");
    startScreen.classList.remove("hidden");
  });
});

document.getElementById("changeSubjectBtn").addEventListener("click", function () {
  startScreen.classList.add("hidden");
  subjectScreen.classList.remove("hidden");
});

// ---------- Start ----------
startBtn.addEventListener("click", async function () {
  startBtn.disabled = true;
  startMessage.textContent = "";

  const result = await apiRequest("/api/exam/questions?subject=" + encodeURIComponent(subject));

  if (!result.ok || !result.data.success) {
    showMessage(startMessage, result.data.message || "Could not load the exam.", "error");
    startBtn.disabled = false;
    return;
  }

  questions = result.data.questions;
  answers = [];
  for (let i = 0; i < questions.length; i++) {
    answers.push(-1);
  }

  document.getElementById("examTitle").textContent = result.data.title;
  // time left comes from the server (so refreshing the page does not give extra time)
  secondsLeft = (result.data.remainingSeconds !== undefined)
    ? result.data.remainingSeconds
    : result.data.durationMinutes * 60;
  currentIndex = 0;
  examRunning = true;

  startScreen.classList.add("hidden");
  examScreen.classList.remove("hidden");

  buildNavigator();
  showQuestion();
  updateTimerText();
  timerId = setInterval(tick, 1000);
});

// ---------- Timer ----------
function updateTimerText() {
  const minutes = Math.floor(secondsLeft / 60);
  const seconds = secondsLeft % 60;
  const timer = document.getElementById("timer");

  timer.textContent = String(minutes).padStart(2, "0") + ":" + String(seconds).padStart(2, "0");

  if (secondsLeft <= 60) {
    timer.classList.add("warning");
  }
}

function tick() {
  secondsLeft--;
  updateTimerText();

  if (secondsLeft <= 0) {
    submitExam(true);       // time is over: submit automatically
  }
}

// ---------- Showing a question ----------
function showQuestion() {
  const q = questions[currentIndex];

  document.getElementById("questionNumber").textContent =
    "Question " + (currentIndex + 1) + " of " + questions.length;
  document.getElementById("questionText").textContent = q.text;

  // difficulty badge: Easy / Medium / Hard
  const badge = document.getElementById("difficultyBadge");
  badge.textContent = q.difficulty;
  badge.className = "difficulty-badge " + String(q.difficulty).toLowerCase();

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
      updateNavigator();
    });
    box.appendChild(button);
  }

  // buttons
  prevBtn.disabled = (currentIndex === 0);
  const isLast = (currentIndex === questions.length - 1);
  nextBtn.classList.toggle("hidden", isLast);
  submitBtn.classList.toggle("hidden", !isLast);

  // progress bar
  const answered = answers.filter(function (a) { return a !== -1; }).length;
  document.getElementById("progressFill").style.width =
    Math.round((answered / questions.length) * 100) + "%";

  updateNavigator();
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

// ---------- Question navigator (numbered buttons) ----------
function buildNavigator() {
  const grid = document.getElementById("navGrid");
  grid.innerHTML = "";

  for (let i = 0; i < questions.length; i++) {
    const button = createElement("button", "nav-btn", i + 1);
    button.type = "button";
    button.addEventListener("click", function () {
      currentIndex = i;
      showQuestion();
    });
    grid.appendChild(button);
  }
}

function updateNavigator() {
  const buttons = document.querySelectorAll("#navGrid .nav-btn");
  for (let i = 0; i < buttons.length; i++) {
    buttons[i].classList.toggle("answered", answers[i] !== -1);
    buttons[i].classList.toggle("current", i === currentIndex);
  }
}

// ---------- Submit ----------
submitBtn.addEventListener("click", function () {
  const unanswered = answers.filter(function (a) { return a === -1; }).length;
  let text = "Submit the exam now? You cannot change your answers after this.";
  if (unanswered > 0) {
    text = "You have " + unanswered + " unanswered question(s). " + text;
  }
  if (confirm(text)) {
    submitExam(false);
  }
});

async function submitExam(autoSubmitted) {
  if (!examRunning) return;           // prevents double submit
  examRunning = false;
  clearInterval(timerId);

  submitBtn.disabled = true;

  const result = await apiRequest("/api/exam/submit", {
    method: "POST",
    body: { subject: subject, answers: answers }
  });

  if (!result.ok || !result.data.success) {
    if (result.status === 400) {
      // the server has no running paper (for example it was restarted): start again
      alert(result.data.message || "The exam is no longer running.");
      window.location.reload();
      return;
    }
    examRunning = true;               // network problem: let the student try again
    submitBtn.disabled = false;
    alert(result.data.message || "Could not submit the exam. Please try again.");
    return;
  }

  showResult(result.data, autoSubmitted);
}

function showResult(data, autoSubmitted) {
  examScreen.classList.add("hidden");
  resultScreen.classList.remove("hidden");

  document.getElementById("resultPercent").textContent = data.percentage + "%";
  document.getElementById("resultGrade").textContent = "Grade " + data.grade;
  document.getElementById("resultStatus").textContent =
    data.status === "Pass" ? "🎉 Congratulations, you passed!" : "You did not pass this time.";
  document.getElementById("resultMarks").textContent =
    "Marks: " + data.marks + " / " + data.totalMarks;
  document.getElementById("resultCorrect").textContent =
    "Correct answers: " + data.correct + " out of " + data.totalQuestions;

  let savedText = data.saved ? "Your result has been saved." : "Warning: the result could not be saved.";
  if (autoSubmitted) {
    savedText = "Time is over - the exam was submitted automatically. " + savedText;
  }
  document.getElementById("resultSaved").textContent = savedText;
}

// Warn the student if they try to close or refresh during the exam
window.addEventListener("beforeunload", function (event) {
  if (examRunning) {
    event.preventDefault();
    event.returnValue = "";
  }
});
