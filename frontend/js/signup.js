// ===== Sign Up page logic =====

const signupForm   = document.getElementById("signupForm");
const nameInput    = document.getElementById("fullName");
const rollInput    = document.getElementById("rollNumber");
const nameError    = document.getElementById("nameError");
const rollError    = document.getElementById("rollError");
const formMessage  = document.getElementById("formMessage");
const signupButton = document.getElementById("signupButton");
const semesterInput = document.getElementById("semester");
const sectionInput  = document.getElementById("section");
const emailInput    = document.getElementById("email");
const semesterError = document.getElementById("semesterError");
const sectionError  = document.getElementById("sectionError");
const emailError    = document.getElementById("emailError");

// Roll number format: 2 digits + BSCS + 3 digits  (example: 26BSCS001)
const ROLL_PATTERN = /^\d{2}BSCS\d{3}$/;

// Name: letters and spaces only, 3 to 50 characters
const NAME_PATTERN = /^[A-Za-z][A-Za-z .'-]{2,49}$/;

// Section: letters or numbers, 1 to 10 characters
const SECTION_PATTERN = /^[A-Za-z0-9]{1,10}$/;

// Email: something@site.com
const EMAIL_PATTERN = /^[A-Za-z0-9._+-]+@[A-Za-z0-9-]+(\.[A-Za-z0-9-]+)+$/;

// Make the section capital letters automatically
sectionInput.addEventListener("input", function () {
  sectionInput.value = sectionInput.value.toUpperCase();
});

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

  if (semesterInput.value === "") {
    setFieldError(semesterInput, semesterError, "Choose your semester.");
    isValid = false;
  } else {
    setFieldError(semesterInput, semesterError, "");
  }

  const section = sectionInput.value.trim();
  if (section === "") {
    setFieldError(sectionInput, sectionError, "Section is required.");
    isValid = false;
  } else if (!SECTION_PATTERN.test(section)) {
    setFieldError(sectionInput, sectionError, "Letters or numbers only (example: A).");
    isValid = false;
  } else {
    setFieldError(sectionInput, sectionError, "");
  }

  const email = emailInput.value.trim();
  if (email === "") {
    setFieldError(emailInput, emailError, "Email is required.");
    isValid = false;
  } else if (!EMAIL_PATTERN.test(email)) {
    setFieldError(emailInput, emailError, "Enter a valid email (example: name@gmail.com).");
    isValid = false;
  } else {
    setFieldError(emailInput, emailError, "");
  }

  return isValid;
}

// When the Create Account button is clicked
signupForm.addEventListener("submit", async function (event) {
  event.preventDefault();
  formMessage.textContent = "";
  formMessage.className = "form-message";

  if (!validateForm()) {
    return;
  }

  signupButton.disabled = true;
  signupButton.textContent = "Creating...";

  // The C++ backend checks the details and saves the new student
  const result = await apiRequest("/api/signup", {
    method: "POST",
    body: {
      fullName: nameInput.value.trim(),
      rollNumber: rollInput.value.trim(),
      semester: Number(semesterInput.value),
      section: sectionInput.value.trim(),
      email: emailInput.value.trim()
    }
  });

  if (result.ok && result.data.success) {
    showMessage(formMessage, "✔ " + result.data.message, "success");
    setTimeout(function () {
      window.location.href = "login.html?registered=1";
    }, 1200);
  } else {
    showMessage(formMessage, result.data.message || "Sign up failed.", "error");
    signupButton.disabled = false;
    signupButton.textContent = "Create Account";
  }
});
