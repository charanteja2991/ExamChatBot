# C++ CLI Examiner Chatbot

A terminal-based AI examiner built with **C++**, powered by the **Google Gemini API**. It conducts interactive examinations on user-selected topics, evaluates submitted answers, provides scores, and offers conceptual hints without immediately revealing the correct answers.

Instead of simply answering questions like a conventional chatbot, this application acts as an examiner — testing your knowledge, identifying mistakes, and helping you understand concepts through interactive assessments.

## Features

- **Topic-Based Examinations:** Generate multiple-choice questions (MCQs) on virtually any topic specified by the user.
- **Adaptive Difficulty:** Starts with medium-difficulty questions and gradually increases difficulty when the user consistently answers correctly.
- **Automatic Evaluation:** Evaluates submitted answers, identifies correct and incorrect responses, and displays the correct options.
- **Score Calculation:** Provides a final score and percentage based on the user's performance.
- **Interactive Doubt Resolution:** Offers conceptual hints and step-by-step guidance when the user struggles with a question.
- **Answer Protection:** Does not reveal or confirm the correct option when the user requests hints before attempting a question.
- **Conversation Context:** Maintains conversation history throughout the session, allowing the examiner to evaluate answers based on previously generated questions.
- **Application Logging:** Records application events, warnings, errors, and function execution details in a log file.
- **Terminal-Based Interface:** Lightweight command-line interface without requiring a graphical environment.

## How It Works

The application uses the Google Gemini API to generate questions, evaluate answers, and provide guidance.

The examiner operates in three primary modes:

### 1. Examination Mode

Provide a topic and request a specific number of questions.

Example:
```text
You: Give me 5 questions on Smart Pointers in C++.
```

The examiner generates multiple-choice questions with four options (A, B, C, D). The correct option is internally marked using an asterisk (`*`).

### 2. Grading Mode

Submit your answers to the generated questions.

Example:
```text
You: 1-B, 2-C, 3-A, 4-D, 5-B
```

The examiner evaluates each answer, indicates whether it is correct or incorrect, reveals the correct option when necessary, and calculates the final score.

Example:
```text
Examiner:

Q1: Correct!
Q2: Incorrect. Correct answer: A
Q3: Correct!
Q4: Correct!
Q5: Incorrect. Correct answer: C

Score: 3/5 (60%)
```

### 3. Doubt / Guidance Mode

If you are unable to solve a question, you can ask the examiner for a hint.

Example:
```text
You: I am confused about question 2. Give me a hint.
```

The examiner provides conceptual explanations and hints to help you reach the answer independently.

**Important:** The examiner will not directly reveal or confirm the correct option until you attempt the question.

## Technologies Used

| Technology | Purpose |
|---|---|
| C++ | Core application logic |
| Google Gemini API | Question generation, evaluation, and guidance |
| libcurl | HTTP communication with the Gemini API |
| nlohmann/json | JSON request construction and response parsing |
| CMake | Build system |
| Logging System | Application event and error tracking |

## Project Structure

```text
CLI-Examiner/
│
├── include/
│   ├── functions.hpp
│   └── logger.hpp
│
├── src/
│   ├── main.cpp
│   ├── functions.cpp
│   └── logger.cpp
│
├── CMakeLists.txt
├── Application.log
└── README.md
```

*The structure above represents the intended organization; adjust it to match the actual repository.*

## Prerequisites

Before building the project, make sure you have:

- A C++ compiler supporting C++17 or later.
- CMake.
- libcurl.
- nlohmann/json.
- A Google Gemini API key.

## Installation and Setup

### 1. Clone the Repository

```bash
git clone https://github.com/USERNAME/CLI-Examiner.git
cd CLI-Examiner
```

Replace `USERNAME` with your GitHub username.

### 2. Install Dependencies

On Arch Linux:

```bash
sudo pacman -S cmake gcc curl nlohmann-json
```

On Ubuntu/Debian:

```bash
sudo apt install cmake g++ libcurl4-openssl-dev nlohmann-json3-dev
```

### 3. Build the Project

```bash
cmake -S . -B build
cmake --build build
```

### 4. Run the Application

Run the generated executable:

```bash
./build/CLI-Examiner
```

The application will prompt you to enter your Gemini API key.

### 5. Get a Gemini API Key

You can obtain an API key through Google AI Studio:

https://aistudio.google.com/apikey

**Security Notice:** Never commit your API key to GitHub. Keep it private and avoid hardcoding it into the source code.

## Usage

Once the application starts, you can interact with the examiner directly through your terminal.

```text
=== C++ CLI Examiner Chatbot ===
Ask for questions on a topic, submit answers to get graded,
or ask for hints.
Type 'exit' or 'quit' to end the session.

You: Give me 3 questions on C++ inheritance.

Examiner:
[Questions generated by Gemini]

You: 1-A, 2-C, 3-B

Examiner:
[Evaluation and final score]

You: exit

Session ended. Good luck!
```

To terminate the session, enter:

```text
exit
```

or

```text
quit
```

## Implementation Highlights

Some of the key implementation aspects of this project include:

- **Gemini API Integration:** Constructs HTTP POST requests using libcurl and communicates with Google's Generative Language API.
- **System Instructions:** Uses a dedicated `BuildSystemInstruction()` function to define the examiner's behavior, examination rules, grading criteria, and guidance restrictions.
- **Conversation Management:** Maintains user and model messages in a JSON conversation history to preserve context across interactions.
- **JSON Processing:** Uses nlohmann/json to serialize requests and parse API responses.
- **Error Handling:** Handles cURL failures, unsuccessful HTTP responses, missing model responses, and JSON parsing errors.
- **Custom Logging:** Implements a logging class to record timestamps, source files, line numbers, function names, and log severity levels.

## License

This project is open-source. Feel free to explore, modify, and improve it.

---

**Built with C++ and Google Gemini API.**
