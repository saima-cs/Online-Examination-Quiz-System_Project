// ===== Shared JavaScript for all pages =====

// Address of the C++ backend.
// If the page was opened from the server itself (for example http://192.168.1.5:18080/login.html
// on a friend's phone or laptop), the same address is used for the API.
// Otherwise (Live Server or a double-clicked file) the local server is used.
const API_BASE = (window.location.protocol.startsWith("http") && window.location.port === "18080")
  ? window.location.origin
  : "http://127.0.0.1:18080";

const TOKEN_KEY   = "oeqs_token";
const STUDENT_KEY = "oeqs_student";

// ---------- Messages ----------
// Show a message inside an element (type = "error" or "success")
function showMessage(element, text, type) {
  element.textContent = text;
  element.className = "form-message " + type;
}

// ---------- Login session (stored in the browser tab) ----------
function saveSession(token, student) {
  sessionStorage.setItem(TOKEN_KEY, token);
  sessionStorage.setItem(STUDENT_KEY, JSON.stringify(student));
}

function getToken() {
  return sessionStorage.getItem(TOKEN_KEY);
}

function getStudent() {
  try {
    return JSON.parse(sessionStorage.getItem(STUDENT_KEY));
  } catch (error) {
    return null;
  }
}

function clearSession() {
  sessionStorage.removeItem(TOKEN_KEY);
  sessionStorage.removeItem(STUDENT_KEY);
}

// Send the student back to the login page if not logged in
function requireLogin() {
  if (!getToken()) {
    window.location.href = "login.html";
    return false;
  }
  return true;
}

async function logout() {
  await apiRequest("/api/logout", { method: "POST" });
  clearSession();
  window.location.href = "login.html";
}

// ---------- Talking to the C++ backend ----------
// Returns { ok, status, data }. It never throws an error.
async function apiRequest(path, options) {
  options = options || {};

  const headers = { "Content-Type": "application/json" };
  const token = getToken();
  if (token) {
    headers["X-Token"] = token;
  }

  let response;
  try {
    response = await fetch(API_BASE + path, {
      method: options.method || "GET",
      headers: headers,
      body: options.body ? JSON.stringify(options.body) : undefined
    });
  } catch (error) {
    return {
      ok: false,
      status: 0,
      data: { success: false, message: "Cannot connect to the server. Is the C++ backend running?" }
    };
  }

  let data;
  try {
    data = await response.json();
  } catch (error) {
    data = { success: false, message: "The server sent an invalid answer." };
  }

  // Session expired (for example the backend was restarted)
  if (response.status === 401 && path !== "/api/login" && path !== "/api/logout") {
    clearSession();
    window.location.href = "login.html";
  }

  return { ok: response.ok, status: response.status, data: data };
}

// ---------- Small helpers ----------
// Create an element safely (text is never treated as HTML)
function createElement(tag, className, text) {
  const element = document.createElement(tag);
  if (className) element.className = className;
  if (text !== undefined) element.textContent = text;
  return element;
}

// Smooth fade-out when moving to another page
function enableSmoothNavigation() {
  document.addEventListener("click", function (event) {
    const link = event.target.closest("a[href]");
    if (!link) return;

    const href = link.getAttribute("href");
    const isInternal = href && !href.startsWith("#") && !href.startsWith("http") && !href.startsWith("mailto:");
    if (!isInternal || link.target === "_blank") return;
    if (event.ctrlKey || event.metaKey || event.shiftKey) return;

    event.preventDefault();
    document.body.classList.add("page-leaving");
    setTimeout(function () {
      window.location.href = href;
    }, 200);
  });
}

// ---------- Runs on every page ----------
document.addEventListener("DOMContentLoaded", function () {
  enableSmoothNavigation();

  // Pages with <body data-protected="true"> need a logged-in student
  if (document.body.dataset.protected !== "true") return;
  if (!requireLogin()) return;

  const student = getStudent();
  if (student) {
    document.querySelectorAll(".js-student-name").forEach(function (el) {
      el.textContent = student.fullName;
    });
    document.querySelectorAll(".js-student-roll").forEach(function (el) {
      el.textContent = student.rollNumber;
    });
  }

  document.querySelectorAll(".js-logout").forEach(function (button) {
    button.addEventListener("click", logout);
  });
});
