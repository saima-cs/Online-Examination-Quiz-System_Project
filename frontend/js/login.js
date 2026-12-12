// ===== Login page logic =====

const loginForm   = document.getElementById("loginForm");
const nameInput   = document.getElementById("fullName");
const rollInput   = document.getElementById("rollNumber");
const nameError   = document.getElementById("nameError");
const rollError   = document.getElementById("rollError");
const formMessage = document.getElementById("formMessage");
const loginButton = document.getElementById("loginButton");

// Roll number format: 2 digits + BSCS + 3 digits  (example: 26BSCS001)
const ROLL_PATTERN = /^\d{2}BSCS\d{3}$/;

// Name: letters and spaces only, at least 3 characters
const NAME_PATTERN = /^[A-Za-z][A-Za-z .'-]{2,}$/;

// If the student is already logged in, go straight to the dashboard
if (getToken()) {
  window.location.href = "dashboard.html";
}

// Coming from the Sign Up page: show a friendly message
if (new URLSearchParams(window.location.search).get("registered") === "1") {
  showMessage(formMessage, "✔ Account created! Now log in with your name and roll number.", "success");
}

// Make roll number capital letters automatically
rollInput.addEventListener("input", function () {
  rollInput.value = rollInput.value.toUpperCase();
});

// Show or clear an error under an input box
function setFieldError(input, errorElement, message) {
  errorElement.textContent = message;
  if (message) {
    input.classList.add("input-error");
  } else {
    input.classList.remove("input-error");
  }
}

// Check both fields. Returns true only if both are correct.
function validateForm() {
  let isValid = true;
  const name = nameInput.value.trim();
  const roll = rollInput.value.trim();

  if (name === "") {
    setFieldError(nameInput, nameError, "Full name is required.");
    isValid = false;
  } else if (!NAME_PATTERN.test(name)) {
    setFieldError(nameInput, nameError, "Enter a valid name (letters only, min 3 characters).");
    isValid = false;
  } else {
    setFieldError(nameInput, nameError, "");
  }

  if (roll === "") {
    setFieldError(rollInput, rollError, "Roll number is required.");
    isValid = false;
  } else if (!ROLL_PATTERN.test(roll)) {
    setFieldError(rollInput, rollError, "Invalid format. Example: 26BSCS001");
    isValid = false;
  } else {
    setFieldError(rollInput, rollError, "");
  }

  return isValid;
}

// When the Login button is clicked
loginForm.addEventListener("submit", async function (event) {
  event.preventDefault();          // stop the page from reloading
  formMessage.textContent = "";
  formMessage.className = "form-message";

  if (!validateForm()) {
    return;
  }

  // Send the details to the C++ backend for checking
  loginButton.disabled = true;
  loginButton.textContent = "Checking...";

  const result = await apiRequest("/api/login", {
    method: "POST",
    body: {
      fullName: nameInput.value.trim(),
      rollNumber: rollInput.value.trim()
    }
  });

  if (result.ok && result.data.success) {
    saveSession(result.data.token, result.data.student);
    showMessage(formMessage, "✔ Welcome, " + result.data.student.fullName + "!", "success");
    setTimeout(function () {
      window.location.href = "dashboard.html";
    }, 700);
  } else {
    showMessage(formMessage, result.data.message || "Login failed.", "error");
    loginButton.disabled = false;
    loginButton.textContent = "Login";
  }
});
