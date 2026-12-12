// ===== Dashboard + Profile page logic =====
// (The project structure has no profile.js, so profile.html also uses this file.)

// Only the profile page has an element with id="profileBox"
let currentStudent = null;

const SECTION_PATTERN = /^[A-Za-z0-9]{1,10}$/;
const EMAIL_PATTERN   = /^[A-Za-z0-9._+-]+@[A-Za-z0-9-]+(\.[A-Za-z0-9-]+)+$/;

function hasValue(text) {
  return text && text !== "-";
}

// Fill the profile boxes with the student's data
function showProfile(s) {
  currentStudent = s;

  document.getElementById("avatar").textContent = s.fullName.charAt(0).toUpperCase();
  document.getElementById("profileName").textContent = s.fullName;
  document.getElementById("profileRoll").textContent = s.rollNumber;
  document.getElementById("pFullName").textContent = s.fullName;
  document.getElementById("pRoll").textContent = s.rollNumber;
  document.getElementById("pProgram").textContent = s.program;
  document.getElementById("pSemester").textContent = s.semester > 0 ? s.semester : "Not set";
  document.getElementById("pSection").textContent = hasValue(s.section) ? s.section : "Not set";
  document.getElementById("pEmail").textContent = hasValue(s.email) ? s.email : "Not set";

  const incomplete = !(s.semester > 0) || !hasValue(s.section) || !hasValue(s.email);
  document.getElementById("incompleteNote").classList.toggle("hidden", !incomplete);
}

function setEditError(input, errorId, message) {
  document.getElementById(errorId).textContent = message;
  input.classList.toggle("input-error", message !== "");
}

function setupEditForm() {
  const editBtn    = document.getElementById("editBtn");
  const editForm   = document.getElementById("editForm");
  const eSemester  = document.getElementById("eSemester");
  const eSection   = document.getElementById("eSection");
  const eEmail     = document.getElementById("eEmail");
  const editMessage = document.getElementById("editMessage");
  const saveBtn    = document.getElementById("saveBtn");

  eSection.addEventListener("input", function () {
    eSection.value = eSection.value.toUpperCase();
  });

  editBtn.addEventListener("click", function () {
    eSemester.value = currentStudent.semester > 0 ? String(currentStudent.semester) : "";
    eSection.value  = hasValue(currentStudent.section) ? currentStudent.section : "";
    eEmail.value    = hasValue(currentStudent.email) ? currentStudent.email : "";
    editMessage.textContent = "";
    setEditError(eSemester, "eSemesterError", "");
    setEditError(eSection, "eSectionError", "");
    setEditError(eEmail, "eEmailError", "");

    editForm.classList.remove("hidden");
    editForm.scrollIntoView({ behavior: "smooth", block: "start" });
  });

  document.getElementById("cancelBtn").addEventListener("click", function () {
    editForm.classList.add("hidden");
  });

  editForm.addEventListener("submit", async function (event) {
    event.preventDefault();
    editMessage.textContent = "";
    editMessage.className = "form-message";

    let valid = true;

    if (eSemester.value === "") {
      setEditError(eSemester, "eSemesterError", "Choose your semester.");
      valid = false;
    } else {
      setEditError(eSemester, "eSemesterError", "");
    }

    const section = eSection.value.trim();
    if (!SECTION_PATTERN.test(section)) {
      setEditError(eSection, "eSectionError", "Letters or numbers only (example: A).");
      valid = false;
    } else {
      setEditError(eSection, "eSectionError", "");
    }

    const email = eEmail.value.trim();
    if (!EMAIL_PATTERN.test(email)) {
      setEditError(eEmail, "eEmailError", "Enter a valid email (example: name@gmail.com).");
      valid = false;
    } else {
      setEditError(eEmail, "eEmailError", "");
    }

    if (!valid) return;

    saveBtn.disabled = true;
    const result = await apiRequest("/api/profile/update", {
      method: "POST",
      body: { semester: Number(eSemester.value), section: section, email: email }
    });
    saveBtn.disabled = false;

    if (result.ok && result.data.success) {
      showProfile(result.data.student);
      saveSession(getToken(), result.data.student);       // keep the browser copy up to date
      editForm.classList.add("hidden");
      showMessage(document.getElementById("profileMessage"), "✔ " + result.data.message, "success");
      window.scrollTo({ top: 0, behavior: "smooth" });
    } else {
      showMessage(editMessage, result.data.message || "Could not save the profile.", "error");
    }
  });
}

async function loadProfile() {
  const box = document.getElementById("profileBox");
  if (!box) return;                       // not the profile page

  const message = document.getElementById("profileMessage");
  const result = await apiRequest("/api/profile");

  if (!result.ok || !result.data.success) {
    message.textContent = result.data.message || "Could not load the profile.";
    message.className = "form-message error";
    return;
  }

  message.textContent = "";
  showProfile(result.data.student);
  setupEditForm();
  box.classList.remove("hidden");
}

document.addEventListener("DOMContentLoaded", loadProfile);

// ===== Dashboard sidebar =====
function setupSidebar() {
  const sidebar = document.getElementById("sidebar");
  if (!sidebar) return;                   // not the dashboard page

  const menuBtn = document.getElementById("menuBtn");
  const overlay = document.getElementById("sidebarOverlay");

  // first letter of the student's name in the round avatar
  const student = getStudent();
  if (student) {
    document.getElementById("sideAvatar").textContent = student.fullName.charAt(0).toUpperCase();
  }

  function closeSidebar() {
    sidebar.classList.remove("open");
    overlay.classList.remove("show");
  }

  menuBtn.addEventListener("click", function () {
    sidebar.classList.toggle("open");
    overlay.classList.toggle("show");
  });
  overlay.addEventListener("click", closeSidebar);
}

document.addEventListener("DOMContentLoaded", setupSidebar);
