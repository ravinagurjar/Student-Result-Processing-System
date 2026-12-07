# Student Result Processing System

## Project Overview

The **Student Result Processing System** is a console-based application developed using C++. It manages student details, calculates subject-wise marks, applies grace marks when applicable, and generates the final result.

The project demonstrates basic Object-Oriented Programming (OOPS) concepts and structured programming in C++.

## Features

- Accepts details of multiple students.
- Stores student and subject information using nested structures.
- Calculates subject-wise and overall marks.
- Automatically applies grace marks according to predefined rules.
- Calculates total marks and percentage.
- Assigns grades and divisions.
- Identifies the class topper.
- Handles multiple students with equal highest percentages (joint toppers).
- Saves the complete result sheet in `result.txt`.
- Validates student count and subject marks.

## Technologies Used

- Programming Language: C++
- Compiler: GCC / G++
- File Handling: `fstream`

## C++ Concepts Used

This project demonstrates the following concepts:

1. Structures
2. Nested Structures
3. Arrays of Structures
4. Functions
5. Function Overloading
6. Function Templates
7. Pass by Reference
8. Conditional Statements
9. Loops
10. File Handling

## Project Specifications

| Specification | Value |
|---|---|
| Maximum Students | 50 |
| Subjects per Student | 5 |
| Internal Marks | 30 |
| External Marks | 70 |
| Total Marks per Subject | 100 |
| Passing Marks | 40 |
| Maximum Grace Marks | 5 |

## Grace Marks Rules

The system follows these rules for awarding grace marks:

- No grace marks are awarded if a student passes all subjects.
- If a student fails in exactly one subject and needs 1–5 marks to pass, the required grace marks are awarded.
- No grace marks are awarded if more than 5 marks are required.
- No grace marks are awarded if a student fails in two or more subjects.
- Grace marks can be awarded only once per student.

## Grading System

| Percentage | Grade | Division |
|---|---|---|
| 75 and above | A | Distinction |
| 60–74.99 | B | First |
| 50–59.99 | C | Second |
| 40–49.99 | D | Third |
| Below 40 | F | Fail |

**Note:** A student failing even one subject after grace marks receives an overall FAIL result, regardless of aggregate percentage.

## Function Overloading

The project implements three overloaded functions named `computeResult()`:

| Function | Purpose |
|---|---|
| `computeResult(Subject &s)` | Calculates the result of one subject. |
| `computeResult(Student &s)` | Calculates the complete result of one student. |
| `computeResult()` | Calculates the results of the entire class and identifies the topper. |

## Function Template

A simple function template named `findHighest()` is used to identify the highest value.

It works with both integer and floating-point arrays to find the highest total marks and percentage.

The system also identifies joint toppers when multiple students have equal highest percentages.

## Project Structure

```text
Student-Result-Processing-System/
│
├── main.cpp
├── README.md
└── result.txt
```

**Note:** `result.txt` is generated automatically when the program executes successfully.

## How to Compile and Run

### Step 1: Clone the Repository

```bash
git clone https://github.com/ravinagurjar/Student-Result-Processing-System.gitOUR_REPOSITORY_LINK
```

### Step 2: Open the Project Folder

```bash
cd Student-Result-Processing-System
```

### Step 3: Compile the Program

```bash
g++ -std=c++11 main.cpp -o main
```

### Step 4: Execute the Program

For Windows:

```bash
main.exe
```

For Linux:

```bash
./main
```

## Output

The program displays:

- Student details
- Subject-wise internal and external marks
- Grace marks awarded
- Subject-wise pass/fail status
- Total marks
- Overall percentage
- Grade and division
- Overall result
- Class topper and joint toppers, if applicable

The complete result sheet is also saved in `result.txt`.

## Learning Outcomes

Through this project, I learned how to:

- Organize related information using structures.
- Implement nested structures and arrays.
- Apply function overloading.
- Understand and implement function templates.
- Perform calculations using conditional statements and loops.
- Handle files using `fstream`.
- Apply basic input validation.
- Implement a practical student result management system.

## Author

**Ravina Gurjar**

B.Tech – Computer Science and Engineering  
Second Year