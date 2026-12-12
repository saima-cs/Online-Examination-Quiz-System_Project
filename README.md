# Online Examination & Quiz System

A web-based exam and quiz system.
**Backend:** C++ (cpp-httplib web framework + nlohmann/json) | **Frontend:** HTML, CSS, JavaScript | **Database:** text files

## Folder structure

```
Online-Examination-Quiz-System/
├── frontend/   (pages, css/, js/)
├── backend/    (C++ source files + httplib.h + json.hpp)
├── database/   (students.txt, results.txt, student_records.csv)
└── README.md
```

## What each backend file does

| File | Purpose |
|---|---|
| main.cpp | Starts the server and defines all API routes |
| Student.h / .cpp | `Student` struct, reads `students.txt` into an array |
| Authentication.h / .cpp | Name + roll number validation, login sessions |
| Examination.h / .cpp | 5 exam subjects, a 50-question bank for each (easy/medium/hard), random 10-question papers, marking |
| Quiz.h / .cpp | Quiz categories (switch), quiz questions, marking |
| Results.h / .cpp | Grades (switch), saving and loading `results.txt`, Excel (CSV) export |
| httplib.h, json.hpp | Third-party single-header libraries (already included) |

Notes:
- `profile.html` uses `js/dashboard.js` (there is no profile.js in the required structure).
- Two files were added for registration: `frontend/signup.html` and `frontend/js/signup.js` (the Sign Up page reuses `css/login.css`).

## Requirements

A C++17 compiler.
- **Windows:** MinGW-w64 g++ (for example from MSYS2). Check with `g++ --version`.
- **Linux / macOS:** g++ or clang++.

## Build

Open a terminal inside the `backend` folder.

**Windows (PowerShell):**
```
g++ -std=c++17 -O2 -D_WIN32_WINNT=0x0A00 main.cpp Student.cpp Authentication.cpp Examination.cpp Quiz.cpp Results.cpp -o server.exe -lws2_32 -lwsock32
```

**Linux / macOS:**
```
g++ -std=c++17 -O2 main.cpp Student.cpp Authentication.cpp Examination.cpp Quiz.cpp Results.cpp -o server -pthread
```

The first build can take 30-60 seconds because the libraries are large.

## Run

Always start the server from inside the `backend` folder (it uses `../database` and `../frontend`).

```
.\server.exe      (Windows)
./server          (Linux / macOS)
```

Then open: **http://127.0.0.1:18080/login.html**

(Opening the pages with Live Server or by double-clicking also works while the backend is running.)

## Letting friends use the system (same Wi-Fi)

`127.0.0.1` always means "this computer", so a friend cannot use that link. Instead:

1. Start the server on your computer. If Windows asks about the **Firewall**, tick **Private networks** and press **Allow access**.
2. In a terminal run `ipconfig` and find the **IPv4 Address** of your Wi-Fi adapter (for example `192.168.1.5`).
3. Your friend (connected to the **same Wi-Fi**) opens `http://192.168.1.5:18080/login.html` (use your own IPv4 address).

Your computer must stay on and the server must keep running. Only do this on a Wi-Fi network you trust.
To use the system from a different network, a tunnelling tool (for example ngrok or Cloudflare Tunnel) or an online server is needed.

## Sign up (new students)

1. Open the login page and click **Create your account** (or open `signup.html`).
2. Enter your full name, roll number (example `26BSCS006`), semester (1-8), section (example `A`) and email, then press **Create Account**.
3. The C++ backend checks the details and saves the student at the end of `database/students.txt`.
4. Log in with the same name and roll number.

Rules: a roll number can be registered only once, and it must look like `26BSCS001`.
A student can change the semester, section and email later on the **My Profile** page with the **Edit Profile** button (name and roll number cannot be changed). Accounts created without these details show "Not set" until they are filled in.
Note: there is no verification, so the first person to register a roll number owns it.

## Excel file with all student records

The backend keeps `database/student_records.csv` up to date **automatically**: when the server starts, after every sign up, and after every exam or quiz result.
Open it with Excel (double-click). Columns: Roll Number, Full Name, Program, Semester, Section, Email, Type (Exam/Quiz), Title, Marks Obtained, Total Marks, Percentage, Grade, Status, Date, Time.
Each exam or quiz attempt is one row. A student with no attempts yet has one row with empty result columns.

Tips:
- Excel does not refresh by itself. Close the file and open it again to see new records.
- **Close the file in Excel before new records arrive.** While it is open, Windows locks it and the server prints a WARNING. No data is lost: the real records are in `students.txt` and `results.txt`, and the file is rebuilt completely at the next sign up or result (or when the server restarts).
- To keep a copy for your work, use Excel's **Save As > Excel Workbook (.xlsx)** under another name.

## Test logins

| Full Name | Roll Number |
|---|---|
| Ali Khan | 26BSCS001 |
| Ayesha Noor | 26BSCS002 |
| Hamza Ahmed | 26BSCS003 |
| Fatima Zahra | 26BSCS004 |
| Usman Ali | 26BSCS005 |

Add more students by adding lines to `database/students.txt`
(format: `RollNumber|Full Name|Program|Semester|Section|Email`). No rebuild is needed.

## API routes

| Method | Route | Purpose |
|---|---|---|
| POST | /api/signup | Register a new student (name + roll number) |
| POST | /api/login | Validate name + roll number, returns a token |
| POST | /api/logout | End the session |
| GET | /api/profile | Student information |
| POST | /api/profile/update | Change semester, section and email |
| GET | /api/exam/questions?subject=ict\|english\|programming\|physics\|islamic | A random 10-question paper from that subject's bank of 50 (without answers) |
| POST | /api/exam/submit | Mark the exam (body: subject + answers) and save the result |
| GET | /api/quiz/questions?category=cpp\|web\|general | Quiz questions |
| POST | /api/quiz/submit | Mark the quiz, save the result, return answer review |
| GET | /api/results | All results of the logged-in student |

## Features

- Roll number format check (`26BSCS001`) on both frontend and C++ backend
- Dashboard with exactly 5 options + separate Logout
- Exam in **5 subjects: Application of ICT, Functional English, Programming Fundamentals, Applied Physics and Islamic Studies**. Each subject has a bank of **50 questions** (20 easy, 20 medium, 10 hard). Every attempt gets **10 random questions** (4 easy + 4 medium + 2 hard) and the 4 options are shuffled too
- The server remembers each student's paper, so refreshing the page gives the same questions and the timer keeps running
- Timed exam (15 minutes, auto-submit), difficulty badge on each question, question navigator, progress bar
- 3 quizzes with correct answers and explanations after submitting
- Results page with average and best score
- Purple and white responsive design

## Changing the question bank

Open `backend/Examination.cpp`. The questions are in 15 arrays, three for each subject: `ICT_`, `ENG_`, `CPP_` (Programming Fundamentals), `PHY_` (Applied Physics) and `ISL_` (Islamic Studies), each with `EASY`, `MEDIUM` and `HARD` (for example `PHY_HARD`).
To change how many questions of each level appear in an exam, edit `EXAM_EASY_COUNT`, `EXAM_MEDIUM_COUNT` and `EXAM_HARD_COUNT` in `Examination.h`, then compile again.

## Troubleshooting

- **"Cannot connect to the server"** - the backend is not running. Start `server.exe` first.
- **Login says "Please log in first" after restarting the server** - sessions are kept in memory; log in again.
- **Port already in use** - close the old server window or change `SERVER_PORT` in `main.cpp`.
- **Linker errors on Windows** - make sure `-lws2_32 -lwsock32` are at the end of the command.
- **Reset results** - delete every line in `database/results.txt` except the two `#` comment lines.
