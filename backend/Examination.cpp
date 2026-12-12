#include "Examination.h"
#include "Results.h"      // for calculateGrade() and getStatus()

#include <ctime>
#include <mutex>
#include <random>

static const int EASY_POOL   = 20;
static const int MEDIUM_POOL = 20;
static const int HARD_POOL   = 10;

// =====================================================================
//  APPLICATION OF ICT: 20 easy + 20 medium + 10 hard = 50 questions
// =====================================================================

// ---------------- EASY (ids 1 - 20) ----------------
static const Question ICT_EASY[20] = {
    { 1, "What does ICT stand for?",
      { "Internet and Computer Technology", "Information and Communication Technology", "Information and Computer Tools", "Internal Communication Technology" }, 1,
      "ICT = Information and Communication Technology." },

    { 2, "Which device is used to type text into a computer?",
      { "Keyboard", "Monitor", "Mouse", "Speaker" }, 0,
      "The keyboard is the main input device for typing." },

    { 3, "Which of these is an output device?",
      { "Keyboard", "Scanner", "Mouse", "Printer" }, 3,
      "A printer gives output on paper; the others are input devices." },

    { 4, "Which part is called the brain of the computer?",
      { "RAM", "Hard disk", "CPU", "Monitor" }, 2,
      "The CPU processes instructions." },

    { 5, "Which of these is an operating system?",
      { "Chrome", "Excel", "Windows", "Google" }, 2,
      "Windows manages the computer; Chrome and Excel are applications." },

    { 6, "How many bits are in one byte?",
      { "4", "8", "16", "2" }, 1,
      "1 byte = 8 bits." },

    { 7, "What does WWW stand for?",
      { "World Wide Web", "World Web Window", "Wide World Web", "Web World Wire" }, 0,
      "WWW = World Wide Web." },

    { 8, "Which software is used to browse websites?",
      { "Excel", "Notepad", "Calculator", "Web browser" }, 3,
      "A web browser (Chrome, Firefox, Edge) opens websites." },

    { 9, "Which keyboard shortcut copies the selected text?",
      { "Ctrl + V", "Ctrl + X", "Ctrl + Z", "Ctrl + C" }, 3,
      "Ctrl + C copies; Ctrl + V pastes." },

    { 10, "Which keyboard shortcut pastes copied text?",
      { "Ctrl + C", "Ctrl + X", "Ctrl + V", "Ctrl + P" }, 2,
      "Ctrl + V pastes the copied item." },

    { 11, "Which of these is a web browser?",
      { "Linux", "Firefox", "Oracle", "Windows" }, 1,
      "Firefox is a web browser." },

    { 12, "MS Word is an example of which type of software?",
      { "Word processing software", "Operating system", "Web browser", "Antivirus" }, 0,
      "Word is used to create and edit documents." },

    { 13, "Which file extension is used for a Word document?",
      { ".docx", ".xlsx", ".pptx", ".mp3" }, 0,
      "Modern Word files end with .docx." },

    { 14, "Which MS Office program is mainly used for spreadsheets?",
      { "Word", "PowerPoint", "Outlook", "Excel" }, 3,
      "Excel works with rows, columns and formulas." },

    { 15, "Which MS Office program is used to make slides for a presentation?",
      { "Excel", "Access", "PowerPoint", "Word" }, 2,
      "PowerPoint is used for slide presentations." },

    { 16, "Which memory loses its data when the computer is switched off?",
      { "ROM", "RAM", "Hard disk", "SSD" }, 1,
      "RAM is volatile (temporary) memory." },

    { 17, "What is the full form of CPU?",
      { "Computer Personal Unit", "Central Processing Unit", "Central Program Unit", "Control Processing Unit" }, 1,
      "CPU = Central Processing Unit." },

    { 18, "Which technology connects a phone to the internet without a cable?",
      { "Wi-Fi", "HDMI", "USB", "VGA" }, 0,
      "Wi-Fi is a wireless network technology." },

    { 19, "Which of these is a storage device?",
      { "Monitor", "Mouse", "Speaker", "Hard disk" }, 3,
      "A hard disk stores files permanently." },

    { 20, "What does the 'e' in email stand for?",
      { "Easy", "Extra", "Electronic", "External" }, 2,
      "Email = electronic mail." }
};

// ---------------- MEDIUM (ids 21 - 40) ----------------
static const Question ICT_MEDIUM[20] = {
    { 21, "Which of these is system software?",
      { "MS Word", "Operating system", "Photoshop", "Tally" }, 1,
      "System software runs the computer; an operating system is the main example." },

    { 22, "What does RAM stand for?",
      { "Random Access Memory", "Read Access Memory", "Rapid Access Memory", "Run Active Memory" }, 0,
      "RAM = Random Access Memory." },

    { 23, "Which protocol is used to transfer web pages?",
      { "FTP", "SMTP", "SSH", "HTTP" }, 3,
      "HTTP (and secure HTTPS) transfers web pages." },

    { 24, "What is the purpose of an IP address?",
      { "To store files", "To speed up the processor", "To identify a device on a network", "To print documents" }, 2,
      "Every device on a network has an IP address." },

    { 25, "In which network topology are all devices connected to a central hub or switch?",
      { "Bus", "Ring", "Star", "Mesh" }, 2,
      "In a star topology every device connects to a central point." },

    { 26, "Which symbol must a formula start with in Excel?",
      { "#", "=", "@", "$" }, 1,
      "Every Excel formula begins with an equals sign." },

    { 27, "Which Excel function adds a range of numbers?",
      { "SUM", "COUNT", "ADD", "TOTAL" }, 0,
      "=SUM(A1:A5) adds the values of A1 to A5." },

    { 28, "Which Word feature checks spelling and grammar mistakes?",
      { "Mail Merge", "Track Changes", "Page Layout", "Spelling and Grammar check" }, 3,
      "It underlines errors and suggests corrections." },

    { 29, "Which shortcut undoes the last action?",
      { "Ctrl + Y", "Ctrl + U", "Ctrl + A", "Ctrl + Z" }, 3,
      "Ctrl + Z = Undo; Ctrl + Y = Redo." },

    { 30, "Malware that locks your files and asks for money is called:",
      { "Spyware", "Adware", "Ransomware", "Firewall" }, 2,
      "Ransomware encrypts files and demands a ransom." },

    { 31, "What does a firewall do?",
      { "Speeds up the internet", "Monitors and filters network traffic", "Stores passwords", "Prints documents" }, 1,
      "A firewall blocks unwanted network connections." },

    { 32, "Which of these is the strongest password?",
      { "T7#kQ9!mZ2", "password123", "12345678", "Ali2020" }, 0,
      "A long mix of letters, numbers and symbols is the hardest to guess." },

    { 33, "What is phishing?",
      { "Fake emails or messages that trick people into giving personal information", "A type of computer hardware", "A programming language", "A backup method" }, 0,
      "Phishing tries to steal passwords or card details." },

    { 34, "What does LAN stand for?",
      { "Large Area Network", "Long Access Network", "Linked Area Node", "Local Area Network" }, 3,
      "A LAN connects computers in a small area like a lab." },

    { 35, "Which unit of data storage is the largest?",
      { "Megabyte (MB)", "Kilobyte (KB)", "Terabyte (TB)", "Gigabyte (GB)" }, 2,
      "KB < MB < GB < TB." },

    { 36, "What is cloud computing?",
      { "A weather forecasting tool", "Using servers, storage and software over the internet", "Saving data only on a USB drive", "A type of printer" }, 1,
      "Cloud services are accessed online instead of on your own computer." },

    { 37, "Which of these is an example of cloud storage?",
      { "Notepad", "Google Drive", "Paint", "Calculator" }, 1,
      "Google Drive stores your files online." },

    { 38, "Which key starts a PowerPoint slideshow from the first slide?",
      { "F5", "F1", "F7", "F12" }, 0,
      "F5 starts from the beginning; Shift + F5 starts from the current slide." },

    { 39, "Which of these is a high-level programming language?",
      { "Machine code", "Binary", "Assembly", "Python" }, 3,
      "Python is a high-level language." },

    { 40, "What does URL stand for?",
      { "Universal Reference Link", "Unified Resource Line", "Uniform Resource Locator", "User Request Locator" }, 2,
      "A URL is the address of a web page." }
};

// ---------------- HARD (ids 41 - 50) ----------------
static const Question ICT_HARD[10] = {
    { 41, "Which Excel function searches the first column of a table and returns a value from the same row?",
      { "HLOOKUP", "VLOOKUP", "MATCH", "COUNTIF" }, 1,
      "VLOOKUP looks down the first column; HLOOKUP looks across the first row." },

    { 42, "Which layer of the OSI model is responsible for routing packets using IP addresses?",
      { "Network layer", "Transport layer", "Data Link layer", "Session layer" }, 0,
      "The Network layer handles IP addressing and routing." },

    { 43, "What is the binary form of the decimal number 10?",
      { "1001", "1100", "1110", "1010" }, 3,
      "8 + 2 = 10, so the binary number is 1010." },

    { 44, "What is the hexadecimal form of the decimal number 255?",
      { "EF", "1F", "FF", "F0" }, 2,
      "255 = 15 x 16 + 15 = FF." },

    { 45, "What is two-factor authentication?",
      { "Using two passwords of the same kind", "Logging in two times", "Using two different proofs of identity, such as a password and a code", "Using two computers" }, 2,
      "A second factor makes stolen passwords less useful." },

    { 46, "Which protocol is used to SEND email from a client to a mail server?",
      { "POP3", "SMTP", "IMAP", "FTP" }, 1,
      "SMTP sends mail; POP3 and IMAP receive it." },

    { 47, "In a database table, which key uniquely identifies each record?",
      { "Primary key", "Foreign key", "Report", "Query" }, 0,
      "A primary key value is different for every row." },

    { 48, "What does DNS do?",
      { "Encrypts data", "Assigns MAC addresses", "Blocks viruses", "Translates domain names into IP addresses" }, 3,
      "DNS works like the phone book of the internet." },

    { 49, "Which of these is NOT a valid IPv4 address?",
      { "192.168.1.1", "172.16.0.5", "8.8.8.8", "10.0.0.256" }, 3,
      "Each part of an IPv4 address can only be 0 to 255." },

    { 50, "In machine learning, which type of learning uses labelled data?",
      { "Unsupervised learning", "Reinforcement learning", "Supervised learning", "Quantum learning" }, 2,
      "Supervised learning learns from examples with known answers." }
};

// =====================================================================
//  FUNCTIONAL ENGLISH: 20 easy + 20 medium + 10 hard = 50 questions
// =====================================================================

// ---------------- EASY (ids 1 - 20) ----------------
static const Question ENG_EASY[20] = {
    { 1, "Choose the correct sentence.",
      { "She go to school.", "She goes to school.", "She going to school.", "She gone to school." }, 1,
      "With 'she' we use 'goes' in the simple present." },

    { 2, "What is the plural of 'child'?",
      { "children", "childs", "childes", "childrens" }, 0,
      "'Child' has an irregular plural: children." },

    { 3, "What is the opposite of 'happy'?",
      { "glad", "joyful", "cheerful", "sad" }, 3,
      "The other three words mean the same as happy." },

    { 4, "Which word is a noun?",
      { "quickly", "beautiful", "book", "sing" }, 2,
      "A noun names a person, place or thing." },

    { 5, "Which word is a verb?",
      { "table", "happy", "jump", "slowly" }, 2,
      "A verb shows an action." },

    { 6, "Choose the correct article: I eat ___ apple every day.",
      { "a", "an", "the", "no article" }, 1,
      "Use 'an' before a vowel sound." },

    { 7, "What is the past tense of 'go'?",
      { "went", "goed", "gone", "going" }, 0,
      "'Go' is irregular: go, went, gone." },

    { 8, "Choose the correct form: She is ___ than her sister.",
      { "tall", "tallest", "more tall", "taller" }, 3,
      "Use 'taller' to compare two people." },

    { 9, "Which punctuation mark ends a question?",
      { ".", "!", ",", "?" }, 3,
      "A question ends with a question mark." },

    { 10, "Choose the correct word: They ___ playing football.",
      { "is", "am", "are", "be" }, 2,
      "'They' goes with 'are'." },

    { 11, "A word with a similar meaning to another word is called a:",
      { "antonym", "synonym", "homonym", "acronym" }, 1,
      "Synonym = same meaning; antonym = opposite meaning." },

    { 12, "Which word is a synonym of 'big'?",
      { "large", "small", "tiny", "thin" }, 0,
      "'Large' means the same as 'big'." },

    { 13, "Which word is a pronoun?",
      { "she", "Ali", "run", "quickly" }, 0,
      "A pronoun takes the place of a noun." },

    { 14, "Choose the correct spelling.",
      { "recieve", "receeve", "receve", "receive" }, 3,
      "Remember: i before e except after c." },

    { 15, "Choose the correct word: I ___ a new phone yesterday.",
      { "buy", "buys", "bought", "buying" }, 2,
      "'Yesterday' needs the past tense: bought." },

    { 16, "Which word is an adjective?",
      { "slowly", "beautiful", "sing", "city" }, 1,
      "An adjective describes a noun." },

    { 17, "Which word is an adverb?",
      { "quick", "quickly", "quickness", "quicker" }, 1,
      "Adverbs often end in -ly and describe verbs." },

    { 18, "Choose the correct preposition: The book is ___ the table.",
      { "on", "and", "quickly", "run" }, 0,
      "'On' shows position." },

    { 19, "What is the plural of 'box'?",
      { "boxs", "boxen", "boxies", "boxes" }, 3,
      "Words ending in x take -es." },

    { 20, "Which word needs a capital letter?",
      { "city", "book", "lahore", "teacher" }, 2,
      "Names of places are proper nouns and start with a capital letter." }
};

// ---------------- MEDIUM (ids 21 - 40) ----------------
static const Question ENG_MEDIUM[20] = {
    { 21, "Choose the correct word: She has been working here ___ 2020.",
      { "for", "since", "from", "at" }, 1,
      "Use 'since' with a starting point in time." },

    { 22, "Choose the correct word: I ___ already finished my work.",
      { "have", "has", "am", "is" }, 0,
      "'I' goes with 'have' in the present perfect." },

    { 23, "Choose the correct passive voice of: The teacher checks the papers.",
      { "The papers is checked by the teacher.", "The papers were checking by the teacher.", "The papers checked by the teacher.", "The papers are checked by the teacher." }, 3,
      "Present passive = is/are + past participle." },

    { 24, "Choose the correct reported speech: She said, 'I am tired.'",
      { "She said that she is tired.", "She said that I was tired.", "She said that she was tired.", "She said that she were tired." }, 2,
      "In reported speech 'am' changes to 'was' and 'I' changes to 'she'." },

    { 25, "Complete the sentence: If it rains, we ___ at home.",
      { "stayed", "would stayed", "will stay", "staying" }, 2,
      "The first conditional uses 'if + present, will + verb'." },

    { 26, "Which sentence is correct?",
      { "He don't like tea.", "He doesn't like tea.", "He didn't liked tea.", "He not like tea." }, 1,
      "With 'he' use 'doesn't' + base verb." },

    { 27, "Choose the correct word: ___ going to the market.",
      { "They're", "Their", "There", "Theyre" }, 0,
      "They're = they are." },

    { 28, "Choose the correct phrase: The match was cancelled ___ the rain.",
      { "because", "although", "despite of", "because of" }, 3,
      "'Because of' is followed by a noun." },

    { 29, "What is a synonym of 'rapid'?",
      { "slow", "weak", "late", "quick" }, 3,
      "'Rapid' and 'quick' both mean fast." },

    { 30, "What is the antonym of 'ancient'?",
      { "old", "historic", "modern", "antique" }, 2,
      "The other words mean very old." },

    { 31, "What does a complete sentence need?",
      { "Only a noun", "A subject and a verb", "Only adjectives", "A question mark" }, 1,
      "A sentence needs a subject and a verb to express a complete thought." },

    { 32, "Identify the tense: She is reading a book.",
      { "Present continuous", "Simple present", "Past continuous", "Future simple" }, 0,
      "is/am/are + verb-ing = present continuous." },

    { 33, "Identify the tense: They had finished before we arrived.",
      { "Past perfect", "Present perfect", "Past simple", "Future perfect" }, 0,
      "had + past participle = past perfect." },

    { 34, "Choose the correct form: I look forward to ___ from you soon.",
      { "hear", "heard", "be hear", "hearing" }, 3,
      "After 'look forward to' we use the -ing form." },

    { 35, "Choose the correct sentence.",
      { "Its a nice day.", "Its' a nice day.", "It's a nice day.", "It s a nice day." }, 2,
      "It's = it is." },

    { 36, "Which greeting is suitable for a formal email to someone you do not know?",
      { "Hey!", "Dear Sir/Madam", "Yo", "Hi buddy" }, 1,
      "Formal emails use polite greetings." },

    { 37, "Which sentence uses commas correctly?",
      { "I bought apples oranges, and bananas.", "I bought apples, oranges, and bananas.", "I bought, apples oranges and bananas.", "I bought apples oranges and, bananas." }, 1,
      "Use commas to separate items in a list." },

    { 38, "The sentence that states the main idea of a paragraph is called the:",
      { "topic sentence", "conclusion", "caption", "footnote" }, 0,
      "The topic sentence tells the reader what the paragraph is about." },

    { 39, "'Honesty is the best policy' is an example of a:",
      { "simile", "metaphor", "slang", "proverb" }, 3,
      "A proverb is a short saying that gives advice." },

    { 40, "Which behaviour shows good listening?",
      { "Interrupting often", "Looking at your phone", "Making eye contact and giving feedback", "Planning your reply only" }, 2,
      "Active listeners show attention and respond." }
};

// ---------------- HARD (ids 41 - 50) ----------------
static const Question ENG_HARD[10] = {
    { 41, "Choose the correct sentence.",
      { "Each of the students have a book.", "Each of the students has a book.", "Each of the students are having a book.", "Each of the students were a book." }, 1,
      "'Each' is singular, so it takes 'has'." },

    { 42, "What does the idiom 'break the ice' mean?",
      { "Start a conversation in an awkward situation", "Destroy something frozen", "End a meeting", "Feel very cold" }, 0,
      "It means to make people feel more relaxed." },

    { 43, "Which sentence has correct parallel structure?",
      { "She likes swimming, to run, and cycling.", "She likes to swim, running, and to cycle.", "She likes swim, running and cycling.", "She likes swimming, running, and cycling." }, 3,
      "List items should use the same form." },

    { 44, "Choose the correct word: If I ___ you, I would apologise.",
      { "am", "was", "were", "be" }, 2,
      "Use 'were' for unreal conditions in the second conditional." },

    { 45, "Choose the correct spelling.",
      { "accomodate", "acommodate", "accommodate", "accommadate" }, 2,
      "Accommodate has double c and double m." },

    { 46, "What type of sentence is this? Although he was tired, he finished the work.",
      { "Simple sentence", "Complex sentence", "Compound sentence", "Sentence fragment" }, 1,
      "It has a dependent clause and an independent clause." },

    { 47, "Which sentence contains a dangling modifier?",
      { "Walking down the street, the trees looked beautiful.", "Walking down the street, I saw beautiful trees.", "While I walked down the street, the trees looked beautiful.", "I saw beautiful trees while walking down the street." }, 0,
      "The trees cannot be the ones walking down the street." },

    { 48, "What does the word 'ambiguous' mean?",
      { "Very clear", "Extremely large", "Very angry", "Having more than one possible meaning" }, 3,
      "An ambiguous statement is unclear." },

    { 49, "Choose the correct word: The new policy will ___ all students.",
      { "effect", "effects", "affecting", "affect" }, 3,
      "'Affect' is a verb; 'effect' is usually a noun." },

    { 50, "What is the difference between 'its' and 'it's'?",
      { "Both mean 'it is'", "'Its' means 'it is'; 'it's' shows possession", "'Its' shows possession; 'it's' means 'it is' or 'it has'", "There is no difference" }, 2,
      "The apostrophe in it's shows a missing letter, not possession." }
};

// =====================================================================
//  PROGRAMMING FUNDAMENTALS (C++): 20 easy + 20 medium + 10 hard = 50 questions
// =====================================================================

// ---------------- EASY (ids 1 - 20) ----------------
static const Question CPP_EASY[20] = {
    { 1, "Which header file is needed to use cout in C++?",
      { "<stdio.h>", "<iostream>", "<conio.h>", "<string>" }, 1,
      "cout belongs to the iostream library." },

    { 2, "Which of these is a valid variable name in C++?",
      { "my_var", "2name", "my-var", "float" }, 0,
      "Names cannot start with a digit, contain '-', or be a keyword." },

    { 3, "What is the result of 5 / 2 when both numbers are integers?",
      { "2.5", "3", "2.0", "2" }, 3,
      "Integer division removes the decimal part." },

    { 4, "Which loop always runs at least once?",
      { "for loop", "while loop", "do-while loop", "if statement" }, 2,
      "do-while checks the condition after running the body." },

    { 5, "The first index of an array in C++ is:",
      { "1", "2", "0", "-1" }, 2,
      "Array indexes start from 0." },

    { 6, "Which keyword immediately exits a loop?",
      { "continue", "break", "exit", "stop" }, 1,
      "break ends the loop at once." },

    { 7, "On most modern systems, how many bytes does an int use?",
      { "4", "1", "2", "8" }, 0,
      "A normal int is typically 4 bytes (32 bits)." },

    { 8, "Which data type is used to store decimal numbers?",
      { "int", "char", "bool", "float" }, 3,
      "float (and double) store numbers with a decimal part." },

    { 9, "Which operator is used to assign a value to a variable?",
      { "==", ":=", "=>", "=" }, 3,
      "= assigns a value; == compares two values." },

    { 10, "What does cout do in a C++ program?",
      { "Reads input from the keyboard", "Declares a variable", "Prints output on the screen", "Ends the program" }, 2,
      "cout sends output to the screen." },

    { 11, "Which symbols start a single-line comment in C++?",
      { "#", "//", "/*", "<!--" }, 1,
      "// comments out the rest of the line." },

    { 12, "Which function is the starting point of every C++ program?",
      { "main()", "start()", "begin()", "run()" }, 0,
      "Execution always begins at main()." },

    { 13, "What is the result of 10 % 3 ?",
      { "1", "3", "0", "3.33" }, 0,
      "% gives the remainder of the division." },

    { 14, "Which data type stores only true or false?",
      { "int", "char", "string", "bool" }, 3,
      "bool can hold true or false." },

    { 15, "Which keyword is used to send a value back from a function?",
      { "break", "exit", "return", "give" }, 2,
      "return sends a value back to the caller." },

    { 16, "Which operator checks whether two values are equal?",
      { "=", "==", "!=", "<>" }, 1,
      "== is the equality operator." },

    { 17, "Which of these is a loop statement?",
      { "if", "while", "switch", "return" }, 1,
      "while repeats code as long as a condition is true." },

    { 18, "Which symbols mark the start and end of a block of code?",
      { "{ }", "( )", "[ ]", "< >" }, 0,
      "Curly braces { } group statements into a block." },

    { 19, "What is the value of x after: int x = 7; x++; ?",
      { "6", "7", "9", "8" }, 3,
      "x++ increases x by 1, so x becomes 8." },

    { 20, "Which object is used to read keyboard input in C++?",
      { "cout", "print", "cin", "scan" }, 2,
      "cin reads input; cout prints output." }
};

// ---------------- MEDIUM (ids 21 - 40) ----------------
static const Question CPP_MEDIUM[20] = {
    { 21, "After int arr[5] = {1, 2, 3}; what is the value of arr[4]?",
      { "3", "0", "Garbage value", "Compile error" }, 1,
      "Elements without a value are set to 0." },

    { 22, "Which operator gives the value stored at a pointer's address?",
      { "*", "&", "::", "->" }, 0,
      "The * (dereference) operator reads the value a pointer points to." },

    { 23, "Which statement is best for choosing between many fixed values of one variable?",
      { "if", "while", "goto", "switch" }, 3,
      "switch compares one variable against many case values." },

    { 24, "How many times does for (int i = 0; i < 5; i++) run?",
      { "4", "6", "5", "Infinite times" }, 2,
      "i takes the values 0, 1, 2, 3, 4 - that is 5 times." },

    { 25, "What does cout << 7 / 2.0; print?",
      { "3", "4", "3.5", "3.0" }, 2,
      "One number is a decimal, so the division keeps the decimal part." },

    { 26, "Which statement skips the rest of the current loop round and starts the next one?",
      { "break", "continue", "skip", "next" }, 1,
      "continue jumps to the next iteration." },

    { 27, "What does this print? int a = 10; int *p = &a; cout << *p;",
      { "10", "The address of a", "0", "Compile error" }, 0,
      "*p is the value stored at the address in p, which is 10." },

    { 28, "Which way of passing arguments lets a function change the original variable?",
      { "Pass by value", "Pass by copy", "Pass by constant", "Pass by reference" }, 3,
      "A reference parameter works on the original variable." },

    { 29, "How many characters can char name[10] hold as a C-style string (with the end marker)?",
      { "10", "11", "8", "9" }, 3,
      "One place is needed for the null character '\\0'." },

    { 30, "What is a struct in C++?",
      { "A type of loop", "A kind of function", "A user-defined type that groups variables", "A header file" }, 2,
      "A struct groups related variables under one name." },

    { 31, "Which loop is the best choice when the number of repetitions is known in advance?",
      { "do-while loop", "for loop", "goto", "switch" }, 1,
      "A for loop keeps the counter, condition and step together." },

    { 32, "What does the && operator mean?",
      { "Logical AND", "Logical OR", "Logical NOT", "Assignment" }, 0,
      "&& is true only when both conditions are true." },

    { 33, "What is printed? int x = 10; if (x > 5 && x < 8) cout << \"A\"; else cout << \"B\";",
      { "B", "A", "AB", "Compile error" }, 0,
      "x < 8 is false, so the else part prints B." },

    { 34, "What happens in a switch if the break statement is missing after a case?",
      { "Compile error", "The program stops", "Only default runs", "Execution continues into the next case" }, 3,
      "Without break the code 'falls through' to the next case." },

    { 35, "Which line is a valid function prototype?",
      { "show void();", "function show();", "void show();", "void show;" }, 2,
      "A prototype has the return type, the name and the parentheses." },

    { 36, "What is the value of 5 + 3 * 2 ?",
      { "16", "11", "13", "10" }, 1,
      "Multiplication comes first: 3 * 2 = 6, then 5 + 6 = 11." },

    { 37, "What does sizeof(char) return?",
      { "2", "1", "4", "8" }, 1,
      "A char always uses 1 byte." },

    { 38, "What does the static keyword do to a local variable?",
      { "Keeps its value between function calls", "Makes it constant", "Makes it visible in all files", "Deletes it after use" }, 0,
      "A static local variable is created once and remembers its value." },

    { 39, "What is the index of the last element of int a[8]?",
      { "8", "9", "0", "7" }, 3,
      "Indexes run from 0 to 7." },

    { 40, "What is the output? int i = 0; while (i < 3) { cout << i; i++; }",
      { "123", "0123", "012", "321" }, 2,
      "i prints as 0, 1 and 2, then the loop stops." }
};

// ---------------- HARD (ids 41 - 50) ----------------
static const Question CPP_HARD[10] = {
    { 41, "After int a = 5; int b = a++ * 2; what are the values of a and b?",
      { "a = 5, b = 10", "a = 6, b = 10", "a = 6, b = 12", "a = 5, b = 12" }, 1,
      "Post-increment uses the old value (5) first: b = 10, then a becomes 6." },

    { 42, "Which statement about a C++ reference is true?",
      { "It must be initialised when it is declared", "It can be null", "It can be changed to refer to another variable later", "It needs the * operator every time it is used" }, 0,
      "A reference must be bound to a variable when created and cannot be re-bound." },

    { 43, "What is printed? int arr[] = {10, 20, 30, 40}; int *p = arr; cout << *(p + 2);",
      { "20", "40", "The address of arr[2]", "30" }, 3,
      "p + 2 points to arr[2], whose value is 30." },

    { 44, "What happens if delete is used twice on the same pointer?",
      { "Nothing happens", "Compile error", "Undefined behaviour (it may crash)", "The memory is allocated again" }, 2,
      "Double deletion is undefined behaviour." },

    { 45, "What does cout << (5 == 5.0); print?",
      { "0", "true", "1", "Compile error" }, 2,
      "5 is converted to 5.0, the comparison is true and cout prints 1." },

    { 46, "How should memory created by int *p = new int[5]; be released?",
      { "delete p;", "delete[] p;", "free(p);", "remove p;" }, 1,
      "Memory allocated with new[] must be released with delete[]." },

    { 47, "What is the output? int x = 3; switch (x) { case 3: cout << \"A\"; case 4: cout << \"B\"; break; default: cout << \"C\"; }",
      { "AB", "A", "ABC", "B" }, 0,
      "case 3 has no break, so execution falls through and prints B too." },

    { 48, "What does f(4) return? int f(int n) { if (n <= 1) return 1; return n * f(n - 1); }",
      { "10", "12", "16", "24" }, 3,
      "It calculates the factorial: 4 * 3 * 2 * 1 = 24." },

    { 49, "What does cout << sizeof(a) / sizeof(a[0]); print for int a[3] = {1, 2, 3}; ?",
      { "12", "4", "1", "3" }, 3,
      "The whole array is 12 bytes and one element is 4 bytes: 12 / 4 = 3." },

    { 50, "What does cout << 10 / 3 * 3.0; print?",
      { "10", "9.99", "9", "3" }, 2,
      "10 / 3 is integer division = 3, then 3 * 3.0 = 9." }
};

// =====================================================================
//  APPLIED PHYSICS: 20 easy + 20 medium + 10 hard = 50 questions
// =====================================================================

// ---------------- EASY (ids 1 - 20) ----------------
static const Question PHY_EASY[20] = {
    { 1, "What is the SI unit of length?",
      { "kilogram", "metre", "second", "kelvin" }, 1,
      "The metre (m) is the SI unit of length." },

    { 2, "What is the SI unit of mass?",
      { "kilogram", "metre", "newton", "joule" }, 0,
      "The kilogram (kg) is the SI unit of mass." },

    { 3, "What is the SI unit of time?",
      { "minute", "hour", "day", "second" }, 3,
      "The second (s) is the SI unit of time." },

    { 4, "What is the SI unit of force?",
      { "joule", "watt", "newton", "pascal" }, 2,
      "Force is measured in newtons (N)." },

    { 5, "What is the SI unit of energy?",
      { "newton", "watt", "joule", "volt" }, 2,
      "Energy and work are measured in joules (J)." },

    { 6, "What is the SI unit of power?",
      { "joule", "watt", "newton", "ampere" }, 1,
      "Power is measured in watts (W)." },

    { 7, "Which formula gives speed?",
      { "distance / time", "distance x time", "time / distance", "mass / volume" }, 0,
      "Speed = distance divided by time." },

    { 8, "Which of these is a vector quantity?",
      { "speed", "mass", "time", "velocity" }, 3,
      "A vector has magnitude and direction; velocity has both." },

    { 9, "Which of these is a scalar quantity?",
      { "force", "velocity", "displacement", "mass" }, 3,
      "A scalar has magnitude only." },

    { 10, "What is the approximate value of acceleration due to gravity on Earth?",
      { "98 m/s²", "0.98 m/s²", "9.8 m/s²", "1.6 m/s²" }, 2,
      "g is about 9.8 m/s² near Earth's surface." },

    { 11, "What is the SI unit of electric current?",
      { "volt", "ampere", "ohm", "watt" }, 1,
      "Current is measured in amperes (A)." },

    { 12, "What is the SI unit of potential difference (voltage)?",
      { "volt", "ampere", "ohm", "coulomb" }, 0,
      "Voltage is measured in volts (V)." },

    { 13, "What is the SI unit of electrical resistance?",
      { "ohm", "volt", "ampere", "watt" }, 0,
      "Resistance is measured in ohms." },

    { 14, "Which equation is Ohm's law?",
      { "V = I / R", "V = R / I", "V = I + R", "V = I x R" }, 3,
      "Voltage equals current times resistance." },

    { 15, "Which of these is a natural source of light?",
      { "Moon", "Mirror", "Sun", "Glass" }, 2,
      "The Sun produces its own light; the Moon only reflects it." },

    { 16, "What is the approximate speed of light in vacuum?",
      { "3 x 10⁶ m/s", "3 x 10⁸ m/s", "3 x 10⁴ m/s", "3 x 10² m/s" }, 1,
      "Light travels about 300,000,000 m/s." },

    { 17, "Sound cannot travel through:",
      { "air", "a vacuum", "water", "steel" }, 1,
      "Sound needs a medium to travel." },

    { 18, "What is the SI unit of frequency?",
      { "hertz", "metre", "second", "joule" }, 0,
      "Frequency is measured in hertz (Hz)." },

    { 19, "What is the boiling point of water at sea level?",
      { "0 °C", "50 °C", "373 °C", "100 °C" }, 3,
      "Water boils at 100 °C (373 K)." },

    { 20, "Which instrument measures temperature?",
      { "barometer", "ammeter", "thermometer", "voltmeter" }, 2,
      "A thermometer measures temperature." }
};

// ---------------- MEDIUM (ids 21 - 40) ----------------
static const Question PHY_MEDIUM[20] = {
    { 21, "Newton's first law of motion is also called the law of:",
      { "gravitation", "inertia", "acceleration", "action" }, 1,
      "A body stays at rest or in uniform motion unless a force acts on it." },

    { 22, "Which equation represents Newton's second law?",
      { "F = m x a", "F = m / a", "F = a / m", "F = m + a" }, 0,
      "Force equals mass times acceleration." },

    { 23, "What is the weight of a 10 kg object if g = 10 m/s²?",
      { "10 N", "1 N", "1000 N", "100 N" }, 3,
      "W = m x g = 10 x 10 = 100 N." },

    { 24, "Which formula gives kinetic energy?",
      { "m g h", "m v", "½ m v²", "F d" }, 2,
      "KE = one half times mass times velocity squared." },

    { 25, "Which formula gives gravitational potential energy?",
      { "½ m v²", "F d", "m g h", "m a" }, 2,
      "PE = mass x gravity x height." },

    { 26, "Which formula gives work done?",
      { "force / displacement", "force x displacement", "mass x velocity", "force + displacement" }, 1,
      "W = F x d (in the direction of the force)." },

    { 27, "Which formula gives power?",
      { "work / time", "work x time", "work + time", "force x time" }, 0,
      "Power is the rate of doing work." },

    { 28, "What does the law of conservation of energy say?",
      { "Energy can be created from nothing", "Energy is always lost", "Energy and mass are the same unit", "Energy can neither be created nor destroyed" }, 3,
      "Energy only changes from one form to another." },

    { 29, "Which mirror always forms a virtual, erect and diminished image?",
      { "Concave mirror", "Plane mirror", "Cylindrical mirror", "Convex mirror" }, 3,
      "A convex mirror spreads the light rays out." },

    { 30, "Which lens is used to correct short-sightedness (myopia)?",
      { "Convex lens", "Plane glass", "Concave lens", "Prism" }, 2,
      "A concave lens diverges the rays before they enter the eye." },

    { 31, "Two 10 Ω resistors are connected in series. What is the total resistance?",
      { "5 Ω", "20 Ω", "10 Ω", "100 Ω" }, 1,
      "In series the resistances add up." },

    { 32, "Two 10 Ω resistors are connected in parallel. What is the total resistance?",
      { "5 Ω", "20 Ω", "10 Ω", "100 Ω" }, 0,
      "1/R = 1/10 + 1/10 = 2/10, so R = 5 Ω." },

    { 33, "What is the relation between frequency f and time period T?",
      { "f = 1 / T", "f = T", "f = T²", "f = 2T" }, 0,
      "Frequency is the inverse of the time period." },

    { 34, "What is the SI unit of pressure?",
      { "newton", "joule", "watt", "pascal" }, 3,
      "Pressure is measured in pascals (Pa)." },

    { 35, "Heat transfer through direct contact of particles is called:",
      { "convection", "radiation", "conduction", "evaporation" }, 2,
      "Conduction passes heat from particle to particle." },

    { 36, "How is the least count of a vernier calliper found?",
      { "Main scale reading x vernier reading", "One main scale division ÷ number of vernier divisions", "Number of vernier divisions ÷ one main scale division", "Total length ÷ 2" }, 1,
      "Least count is the smallest value the instrument can measure." },

    { 37, "What is the SI unit of electric charge?",
      { "ampere", "coulomb", "volt", "farad" }, 1,
      "Charge is measured in coulombs (C)." },

    { 38, "Which colour of visible light has the longest wavelength?",
      { "Red", "Violet", "Blue", "Green" }, 0,
      "Red has the longest wavelength and violet the shortest." },

    { 39, "The image formed by a plane mirror is:",
      { "real and inverted", "real and magnified", "virtual and diminished", "virtual and the same size as the object" }, 3,
      "A plane mirror gives a virtual, erect, same-size image." },

    { 40, "What is displacement?",
      { "The total length of the path covered", "Distance divided by time", "The change in position of an object, with direction", "Mass times velocity" }, 2,
      "Displacement is the shortest distance with a direction." }
};

// ---------------- HARD (ids 41 - 50) ----------------
static const Question PHY_HARD[10] = {
    { 41, "A car starts from rest and reaches 20 m/s in 5 s. What is its acceleration?",
      { "5 m/s²", "4 m/s²", "100 m/s²", "0.25 m/s²" }, 1,
      "a = (v - u) / t = 20 / 5 = 4 m/s²." },

    { 42, "What is the kinetic energy of a 2 kg body moving at 3 m/s?",
      { "9 J", "6 J", "18 J", "3 J" }, 0,
      "KE = ½ x 2 x 3² = 9 J." },

    { 43, "A body starts from rest with a = 2 m/s² and travels 25 m. What is its final speed? (v² = u² + 2as)",
      { "5 m/s", "25 m/s", "50 m/s", "10 m/s" }, 3,
      "v² = 0 + 2 x 2 x 25 = 100, so v = 10 m/s." },

    { 44, "If the length of a wire is doubled (same material and thickness), its resistance:",
      { "becomes half", "stays the same", "becomes double", "becomes four times" }, 2,
      "Resistance is directly proportional to length." },

    { 45, "How much energy does a 100 W bulb use in 10 hours?",
      { "10 kWh", "0.1 kWh", "1 kWh", "100 kWh" }, 2,
      "100 W x 10 h = 1000 Wh = 1 kWh." },

    { 46, "A screw gauge has a pitch of 1 mm and 100 circular scale divisions. What is its least count?",
      { "0.1 mm", "0.01 mm", "1 mm", "0.001 mm" }, 1,
      "Least count = pitch / number of divisions = 1 / 100 mm." },

    { 47, "Total internal reflection can happen when light travels from:",
      { "a denser to a rarer medium at an angle greater than the critical angle", "a rarer to a denser medium at any angle", "a denser to a rarer medium at 0°", "vacuum to glass" }, 0,
      "Both conditions are needed." },

    { 48, "What is the momentum of a 5 kg mass moving at 4 m/s?",
      { "9 kg m/s", "1.25 kg m/s", "80 kg m/s", "20 kg m/s" }, 3,
      "p = m x v = 5 x 4 = 20 kg m/s." },

    { 49, "Sound generally travels fastest in:",
      { "liquids", "gases", "a vacuum", "solids" }, 3,
      "Particles in solids are closest, so sound moves fastest there." },

    { 50, "What is the Doppler effect?",
      { "Bending of light at a surface", "Splitting of white light into colours", "Change in the observed frequency due to relative motion of source and observer", "Reflection of sound from a wall" }, 2,
      "A passing ambulance siren sounds higher when approaching and lower when leaving." }
};

// =====================================================================
//  ISLAMIC STUDIES: 20 easy + 20 medium + 10 hard = 50 questions
// =====================================================================

// ---------------- EASY (ids 1 - 20) ----------------
static const Question ISL_EASY[20] = {
    { 1, "How many pillars of Islam are there?",
      { "Four", "Five", "Six", "Seven" }, 1,
      "The five pillars are Shahada, Salah, Zakat, Sawm and Hajj." },

    { 2, "What is the first pillar of Islam?",
      { "Shahada (declaration of faith)", "Salah", "Zakat", "Hajj" }, 0,
      "Shahada is the testimony of faith." },

    { 3, "How many daily prayers (Salah) are obligatory?",
      { "Three", "Four", "Six", "Five" }, 3,
      "Fajr, Zuhr, Asr, Maghrib and Isha." },

    { 4, "Which holy book was revealed to Prophet Muhammad (PBUH)?",
      { "Torah (Tawrat)", "Psalms (Zabur)", "The Holy Quran", "Gospel (Injil)" }, 2,
      "The Quran was revealed to Prophet Muhammad (PBUH)." },

    { 5, "Who is the last prophet of Islam?",
      { "Hazrat Isa (AS)", "Hazrat Musa (AS)", "Prophet Muhammad (PBUH)", "Hazrat Ibrahim (AS)" }, 2,
      "Prophet Muhammad (PBUH) is the final messenger." },

    { 6, "In which month do Muslims fast?",
      { "Muharram", "Ramadan", "Rajab", "Shawwal" }, 1,
      "Fasting (Sawm) is obligatory in Ramadan." },

    { 7, "What is the obligatory pilgrimage to Makkah called?",
      { "Hajj", "Zakat", "Sawm", "Salah" }, 0,
      "Hajj is the fifth pillar of Islam." },

    { 8, "Towards which place do Muslims face while praying?",
      { "Masjid-e-Nabawi in Madinah", "Al-Aqsa in Jerusalem", "Masjid Quba", "The Kaaba in Makkah" }, 3,
      "The Kaaba is the Qibla." },

    { 9, "How many Surahs (chapters) are there in the Holy Quran?",
      { "100", "110", "124", "114" }, 3,
      "The Quran has 114 Surahs." },

    { 10, "In which city was Prophet Muhammad (PBUH) born?",
      { "Madinah", "Taif", "Makkah", "Jerusalem" }, 2,
      "He was born in Makkah." },

    { 11, "Which angel brought the revelation to the Prophet (PBUH)?",
      { "Mikail (AS)", "Jibreel (AS)", "Israfil (AS)", "Izraeel (AS)" }, 1,
      "Jibreel (Gabriel) brought Allah's revelation." },

    { 12, "Which is the first Surah of the Quran?",
      { "Al-Fatihah", "Al-Baqarah", "Al-Ikhlas", "An-Nas" }, 0,
      "Al-Fatihah opens the Quran." },

    { 13, "What is Zakat?",
      { "An obligatory yearly charity given from wealth to the needy", "Fasting in Ramadan", "The daily prayers", "The pilgrimage to Makkah" }, 0,
      "Zakat is the third pillar of Islam." },

    { 14, "Which Eid comes after the month of Ramadan?",
      { "Eid-ul-Adha", "Ashura", "Shab-e-Barat", "Eid-ul-Fitr" }, 3,
      "Eid-ul-Fitr is celebrated on 1 Shawwal." },

    { 15, "What is the special congregational prayer on Friday called?",
      { "Fajr", "Tahajjud", "Jumu'ah", "Taraweeh" }, 2,
      "Jumu'ah is offered at noon on Friday." },

    { 16, "What is the Prophet's (PBUH) migration from Makkah to Madinah called?",
      { "Mi'raj", "Hijrah", "Isra", "Umrah" }, 1,
      "Hijrah took place in 622 CE." },

    { 17, "Which prayer is offered before sunrise?",
      { "Zuhr", "Fajr", "Asr", "Maghrib" }, 1,
      "Fajr is the dawn prayer." },

    { 18, "Which prayer is offered just after sunset?",
      { "Maghrib", "Fajr", "Zuhr", "Isha" }, 0,
      "Maghrib is the sunset prayer." },

    { 19, "In which language was the Holy Quran revealed?",
      { "Urdu", "Persian", "Hebrew", "Arabic" }, 3,
      "The Quran was revealed in Arabic." },

    { 20, "Who was the first wife of Prophet Muhammad (PBUH)?",
      { "Hazrat Aisha (RA)", "Hazrat Hafsa (RA)", "Hazrat Khadijah (RA)", "Hazrat Fatimah (RA)" }, 2,
      "Hazrat Khadijah (RA) was his first wife." }
};

// ---------------- MEDIUM (ids 21 - 40) ----------------
static const Question ISL_MEDIUM[20] = {
    { 21, "With which Surah did the first revelation begin?",
      { "Surah Al-Fatihah", "Surah Al-Alaq", "Surah Al-Baqarah", "Surah Al-Mudassir" }, 1,
      "The first verses of Surah Al-Alaq were revealed first." },

    { 22, "In which cave did the first revelation come?",
      { "Cave Hira", "Cave Thawr", "Cave Uhud", "Cave Safa" }, 0,
      "The Prophet (PBUH) received it in Cave Hira." },

    { 23, "The Islamic (Hijri) calendar starts from which event?",
      { "The birth of the Prophet (PBUH)", "The first revelation", "The conquest of Makkah", "The Hijrah to Madinah" }, 3,
      "The Hijri calendar begins with the Hijrah." },

    { 24, "What is the first month of the Islamic calendar?",
      { "Safar", "Ramadan", "Muharram", "Rajab" }, 2,
      "Muharram is the first month." },

    { 25, "What is the rate of Zakat on savings above the Nisab?",
      { "5%", "10%", "2.5%", "20%" }, 2,
      "Zakat on savings is one fortieth, which is 2.5%." },

    { 26, "Which is the longest Surah of the Quran?",
      { "Al-Imran", "Al-Baqarah", "An-Nisa", "Al-Maidah" }, 1,
      "Al-Baqarah has 286 verses." },

    { 27, "How many Rakats are in the Fard (obligatory) part of the Fajr prayer?",
      { "2", "3", "4", "5" }, 0,
      "Fajr has 2 Fard Rakats." },

    { 28, "How many Rakats are in the Fard part of the Maghrib prayer?",
      { "2", "4", "5", "3" }, 3,
      "Maghrib has 3 Fard Rakats." },

    { 29, "In which year after Hijrah was the Battle of Badr fought?",
      { "1 AH", "5 AH", "8 AH", "2 AH" }, 3,
      "Badr took place in Ramadan, 2 AH." },

    { 30, "Which was the first mosque built after the Prophet's (PBUH) Hijrah?",
      { "Masjid al-Aqsa", "Masjid al-Haram", "Masjid Quba", "Masjid an-Nabawi" }, 2,
      "Masjid Quba was built first, near Madinah." },

    { 31, "At what time does the daily fast begin?",
      { "At sunrise", "At dawn (Fajr time)", "At midnight", "At Zuhr" }, 1,
      "The fast starts at dawn and ends at sunset." },

    { 32, "What does the Kalimah Shahadah declare?",
      { "There is no god but Allah and Muhammad (PBUH) is His messenger", "Pray five times a day", "Give charity every year", "Visit Makkah once in life" }, 0,
      "It is the declaration of faith." },

    { 33, "In which Islamic month is Hajj performed?",
      { "Dhul-Hijjah", "Ramadan", "Muharram", "Shawwal" }, 0,
      "Hajj takes place from 8 to 12 Dhul-Hijjah." },

    { 34, "Eid-ul-Adha remembers the sacrifice of which prophet?",
      { "Hazrat Musa (AS)", "Hazrat Yusuf (AS)", "Hazrat Nuh (AS)", "Hazrat Ibrahim (AS)" }, 3,
      "Hazrat Ibrahim (AS) was ready to sacrifice his son Ismail (AS) for Allah." },

    { 35, "Which peace treaty was signed between the Prophet (PBUH) and Quraysh in 6 AH?",
      { "Charter of Madinah", "Pledge of Aqabah", "Treaty of Hudaybiyyah", "Treaty of Khaybar" }, 2,
      "It was signed near Makkah in 6 AH." },

    { 36, "Who was the first Caliph of Islam?",
      { "Hazrat Umar (RA)", "Hazrat Abu Bakr Siddique (RA)", "Hazrat Uthman (RA)", "Hazrat Ali (RA)" }, 1,
      "Hazrat Abu Bakr (RA) became Caliph after the Prophet (PBUH)." },

    { 37, "Who was the second Caliph of Islam?",
      { "Hazrat Abu Bakr (RA)", "Hazrat Umar bin Khattab (RA)", "Hazrat Uthman (RA)", "Hazrat Ali (RA)" }, 1,
      "Hazrat Umar (RA) followed Hazrat Abu Bakr (RA)." },

    { 38, "Which title is given to Hazrat Ibrahim (AS)?",
      { "Khalilullah (Friend of Allah)", "Kaleemullah", "Ruhullah", "Safiullah" }, 0,
      "Kaleemullah is Musa (AS), Ruhullah is Isa (AS)." },

    { 39, "About how many years did the revelation of the Quran take?",
      { "10 years", "30 years", "40 years", "23 years" }, 3,
      "It was revealed gradually over about 23 years." },

    { 40, "What is Sadaqah?",
      { "A compulsory yearly tax", "A kind of prayer", "Voluntary charity", "A pilgrimage" }, 2,
      "Sadaqah is given by choice, at any time." }
};

// ---------------- HARD (ids 41 - 50) ----------------
static const Question ISL_HARD[10] = {
    { 41, "Which Surah does not begin with Bismillah?",
      { "Surah Al-Fatihah", "Surah At-Tawbah", "Surah Al-Ikhlas", "Surah Al-Baqarah" }, 1,
      "At-Tawbah is the only Surah without it at the start." },

    { 42, "What is Hadith?",
      { "The sayings, actions and approvals of the Prophet (PBUH)", "The revealed words of Allah", "The history of earlier prophets", "The rules of Hajj only" }, 0,
      "Hadith is the record of the Prophet's teachings." },

    { 43, "What does Ijma mean in Islamic law?",
      { "Analogical reasoning", "The Holy Quran", "The sayings of the Prophet (PBUH)", "Consensus of Muslim scholars" }, 3,
      "Ijma is agreement of scholars on a ruling." },

    { 44, "What does Qiyas mean in Islamic law?",
      { "Consensus of scholars", "The Holy Quran", "Analogical reasoning", "The sayings of the Prophet (PBUH)" }, 2,
      "Qiyas applies an existing ruling to a similar new case." },

    { 45, "Ayat-ul-Kursi is a verse of which Surah?",
      { "Surah Al-Imran", "Surah An-Nisa", "Surah Al-Baqarah", "Surah Al-Ikhlas" }, 2,
      "It is verse 255 of Al-Baqarah." },

    { 46, "In which year (CE) did the Hijrah take place?",
      { "570 CE", "622 CE", "610 CE", "632 CE" }, 1,
      "The Hijrah was in 622 CE." },

    { 47, "At what age did the Prophet (PBUH) receive the first revelation?",
      { "40 years", "25 years", "33 years", "63 years" }, 0,
      "He was 40 when Jibreel (AS) came to him in Cave Hira." },

    { 48, "In which year after Hijrah was Makkah conquered?",
      { "2 AH", "6 AH", "10 AH", "8 AH" }, 3,
      "The conquest of Makkah was in Ramadan, 8 AH." },

    { 49, "How many prophets are named in the Holy Quran?",
      { "10", "40", "124", "25" }, 3,
      "Twenty-five prophets are mentioned by name." },

    { 50, "Which night is described in the Quran as better than a thousand months?",
      { "Shab-e-Barat", "The night of Ashura", "Laylat-ul-Qadr", "The night of Eid" }, 2,
      "Surah Al-Qadr describes it." }
};

// =====================================================================
//  Subjects
// =====================================================================

ExamSubject examSubjectFromName(const std::string& name) {
    if (name == "ict") {
        return SUBJECT_ICT;
    } else if (name == "english") {
        return SUBJECT_ENGLISH;
    } else if (name == "programming") {
        return SUBJECT_PROGRAMMING;
    } else if (name == "physics") {
        return SUBJECT_PHYSICS;
    } else if (name == "islamic") {
        return SUBJECT_ISLAMIC;
    }
    return SUBJECT_INVALID;
}

std::string getExamTitle(ExamSubject subject) {
    switch (subject) {
        case SUBJECT_ICT:
            return "Application of ICT - Exam";
        case SUBJECT_ENGLISH:
            return "Functional English - Exam";
        case SUBJECT_PROGRAMMING:
            return "Programming Fundamentals - Exam";
        case SUBJECT_PHYSICS:
            return "Applied Physics - Exam";
        case SUBJECT_ISLAMIC:
            return "Islamic Studies - Exam";
        default:
            return "Unknown Exam";
    }
}

// Find a bank question by subject and id (1..50). Returns nullptr for a wrong id.
static const Question* findBankQuestion(ExamSubject subject, int id) {
    const Question* easy;
    const Question* medium;
    const Question* hard;

    switch (subject) {
        case SUBJECT_ICT:
            easy = ICT_EASY;  medium = ICT_MEDIUM;  hard = ICT_HARD;
            break;
        case SUBJECT_ENGLISH:
            easy = ENG_EASY;  medium = ENG_MEDIUM;  hard = ENG_HARD;
            break;
        case SUBJECT_PROGRAMMING:
            easy = CPP_EASY;  medium = CPP_MEDIUM;  hard = CPP_HARD;
            break;
        case SUBJECT_PHYSICS:
            easy = PHY_EASY;  medium = PHY_MEDIUM;  hard = PHY_HARD;
            break;
        case SUBJECT_ISLAMIC:
            easy = ISL_EASY;  medium = ISL_MEDIUM;  hard = ISL_HARD;
            break;
        default:
            return nullptr;
    }

    if (id >= 1 && id <= EASY_POOL) {
        return &easy[id - 1];
    } else if (id > EASY_POOL && id <= EASY_POOL + MEDIUM_POOL) {
        return &medium[id - EASY_POOL - 1];
    } else if (id > EASY_POOL + MEDIUM_POOL && id <= EXAM_BANK_SIZE) {
        return &hard[id - EASY_POOL - MEDIUM_POOL - 1];
    }
    return nullptr;
}

std::string getQuestionDifficulty(int questionId) {
    if (questionId <= EASY_POOL) {
        return "Easy";
    } else if (questionId <= EASY_POOL + MEDIUM_POOL) {
        return "Medium";
    }
    return "Hard";
}

// =====================================================================
//  EXAM PAPERS: remembers which 10 questions each student received
// =====================================================================

const int MAX_PAPERS = 200;

struct ExamPaper {
    std::string rollNumber;
    ExamSubject subject;
    int         questionIds[MAX_QUESTIONS];
    int         optionOrder[MAX_QUESTIONS][4];   // order in which the 4 options were shown
    int         count;
    std::time_t startTime;
    bool        active;
};

static ExamPaper  papers[MAX_PAPERS];
static std::mutex paperMutex;

// random number from 0 to limit-1
static int randomNumber(int limit) {
    static std::random_device device;
    static std::mt19937 generator(device());
    return (int)(generator() % (unsigned int)limit);
}

// Pick "need" different random ids from one pool.
// The pool has the ids firstId, firstId+1, ... firstId+poolSize-1.
static int pickFromPool(int firstId, int poolSize, int need, int picked[]) {
    int ids[EXAM_BANK_SIZE];
    for (int i = 0; i < poolSize; i++) {
        ids[i] = firstId + i;
    }

    // shuffle only as far as needed (partial Fisher-Yates)
    for (int i = 0; i < need && i < poolSize; i++) {
        int j = i + randomNumber(poolSize - i);
        int temp = ids[i];
        ids[i] = ids[j];
        ids[j] = temp;
        picked[i] = ids[i];
    }
    return need;
}

// Make the 4 options appear in a random order (the correct answer moves with its option).
// Questions that have an option like "None of these" keep their normal order.
static void makeOptionOrder(const Question& q, int order[4]) {
    for (int i = 0; i < 4; i++) {
        order[i] = i;
    }

    for (int i = 0; i < 4; i++) {
        if (q.options[i] == "None of these" || q.options[i] == "All of the above") {
            return;
        }
    }

    for (int i = 3; i > 0; i--) {                 // Fisher-Yates shuffle
        int j = randomNumber(i + 1);
        int temp = order[i];
        order[i] = order[j];
        order[j] = temp;
    }
}

// Build the question exactly as the student saw it, using the saved option order.
static bool buildPaperQuestion(ExamSubject subject, int id, const int order[4], Question& out) {
    const Question* original = findBankQuestion(subject, id);
    if (original == nullptr) {
        return false;
    }

    out = *original;
    for (int i = 0; i < 4; i++) {
        out.options[i] = original->options[order[i]];
        if (order[i] == original->correctIndex) {
            out.correctIndex = i;               // new position of the correct answer
        }
    }
    return true;
}

// index of the running paper of a student for one subject, or -1
static int findActivePaper(const std::string& rollNumber, ExamSubject subject) {
    for (int i = 0; i < MAX_PAPERS; i++) {
        if (papers[i].active && papers[i].subject == subject && papers[i].rollNumber == rollNumber) {
            return i;
        }
    }
    return -1;
}

// a free slot, or the oldest slot if all are used
static int findFreeSlot() {
    int oldest = 0;
    for (int i = 0; i < MAX_PAPERS; i++) {
        if (!papers[i].active) {
            return i;
        }
        if (papers[i].startTime < papers[oldest].startTime) {
            oldest = i;
        }
    }
    return oldest;
}

int startExamPaper(const std::string& rollNumber, ExamSubject subject,
                   Question questions[], int maxCount, int& remainingSeconds) {
    if (subject == SUBJECT_INVALID) {
        return 0;
    }

    std::lock_guard<std::mutex> lock(paperMutex);

    const int totalSeconds = EXAM_DURATION_MINUTES * 60;
    std::time_t now = std::time(nullptr);

    int slot = findActivePaper(rollNumber, subject);

    // Resume the running paper if there is still time left
    if (slot != -1) {
        int elapsed = (int)(now - papers[slot].startTime);
        if (elapsed < totalSeconds) {
            remainingSeconds = totalSeconds - elapsed;
        } else {
            papers[slot].active = false;     // time was over: a new paper will be made
            slot = -1;
        }
    }

    // Make a new random paper
    if (slot == -1) {
        slot = findFreeSlot();

        int picked[EXAM_QUESTIONS_PER_PAPER];
        int count = 0;
        count += pickFromPool(1,                           EASY_POOL,   EXAM_EASY_COUNT,   picked + count);
        count += pickFromPool(EASY_POOL + 1,               MEDIUM_POOL, EXAM_MEDIUM_COUNT, picked + count);
        count += pickFromPool(EASY_POOL + MEDIUM_POOL + 1, HARD_POOL,   EXAM_HARD_COUNT,   picked + count);

        papers[slot].rollNumber = rollNumber;
        papers[slot].subject    = subject;
        papers[slot].count      = count;
        papers[slot].startTime  = now;
        papers[slot].active     = true;
        for (int i = 0; i < count; i++) {
            papers[slot].questionIds[i] = picked[i];
            makeOptionOrder(*findBankQuestion(subject, picked[i]), papers[slot].optionOrder[i]);
        }
        remainingSeconds = totalSeconds;
    }

    // Copy the paper's questions to the caller
    int given = 0;
    for (int i = 0; i < papers[slot].count && i < maxCount; i++) {
        if (buildPaperQuestion(subject, papers[slot].questionIds[i], papers[slot].optionOrder[i], questions[given])) {
            given++;
        }
    }
    return given;
}

bool gradeExamPaper(const std::string& rollNumber, ExamSubject subject,
                    const int answers[], int answerCount, ScoreSummary& summary) {
    std::lock_guard<std::mutex> lock(paperMutex);

    int slot = findActivePaper(rollNumber, subject);
    if (slot == -1) {
        return false;
    }

    Question questions[MAX_QUESTIONS];
    int count = 0;
    for (int i = 0; i < papers[slot].count; i++) {
        if (buildPaperQuestion(subject, papers[slot].questionIds[i], papers[slot].optionOrder[i], questions[count])) {
            count++;
        }
    }

    summary = calculateScore(questions, count, answers, answerCount, EXAM_MARKS_PER_QUESTION);
    papers[slot].active = false;              // the paper is finished
    return true;
}

ScoreSummary calculateScore(const Question questions[], int questionCount,
                            const int answers[], int answerCount, int marksPerQuestion) {
    ScoreSummary summary;
    summary.correct = 0;

    for (int i = 0; i < questionCount; i++) {
        if (i < answerCount && answers[i] == questions[i].correctIndex) {
            summary.correct++;
        }
    }

    summary.totalQuestions = questionCount;
    summary.marks          = summary.correct * marksPerQuestion;
    summary.totalMarks     = questionCount * marksPerQuestion;

    if (summary.totalMarks > 0) {
        summary.percentage = (summary.marks * 100) / summary.totalMarks;
    } else {
        summary.percentage = 0;
    }

    summary.grade  = calculateGrade(summary.percentage);
    summary.status = getStatus(summary.percentage);
    return summary;
}
