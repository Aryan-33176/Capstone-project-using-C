# Student Record Management System using C

> **Capstone Project – Programming in C**  
> **Team Name:** Tech Titans.  
> **Batch:** 16.  
> **Team Members:** Aryan Pathak (590033176) , Ritesh Bansal (590036924).

## 1. Project Title
Student Record Management System using C

## 2. Problem Statement
Maintaining student information manually can be time-consuming and may lead to errors. This project provides a simple menu-driven C program to store and manage student records digitally. It supports adding, viewing, searching, updating and deleting records.

## 3. Objectives
- Store student details in a file for use between program runs.
- Add new student records.
- Display all saved records.
- Search records using a unique roll number.
- Update and delete existing records.
- Practise fundamental C programming concepts.

## 4. Features
1. Add a student with roll number, name, course and marks.
2. Prevent duplicate roll numbers.
3. Display all saved student records.
4. Search for a student by roll number.
5. Update a student's name, course and marks.
6. Delete a student record.
7. Validate roll number and marks input.
8. Save records in `students.dat` using binary file handling.

## 5. Algorithm
1. Start the program.
2. Display the main menu.
3. Read the user's choice.
4. Use a `switch` statement to call the selected function.
5. For Add: accept details, check duplicate roll number, and append the record to the file.
6. For Display: read and print every record from the file.
7. For Search: compare the entered roll number with stored records.
8. For Update: find the record and overwrite it with updated details.
9. For Delete: copy all records except the selected record to a temporary file, then replace the original file.
10. Repeat the menu until the user selects Exit.
11. Stop.

## 6. Pseudocode
```text
START
REPEAT
    DISPLAY menu
    INPUT choice
    SWITCH choice
        1: ADD student record
        2: DISPLAY all records
        3: SEARCH by roll number
        4: UPDATE matching record
        5: DELETE matching record
        0: EXIT
        OTHERWISE: DISPLAY invalid choice
UNTIL choice = 0
STOP
```

## 7. Flowchart
```mermaid
flowchart TD
    A([Start]) --> B[Display Menu]
    B --> C[/Enter Choice/]
    C --> D{Choice}
    D -->|1| E[Add Student]
    D -->|2| F[Display Records]
    D -->|3| G[Search Student]
    D -->|4| H[Update Student]
    D -->|5| I[Delete Student]
    D -->|0| J([Stop])
    D -->|Other| K[Invalid Choice]
    E --> B
    F --> B
    G --> B
    H --> B
    I --> B
    K --> B
```

## 8. C Programming Concepts Used
- **Structure (`struct`):** Groups roll number, name, course and marks into one student record.
- **Functions:** Separates add, display, search, update and delete operations.
- **Loops:** `do-while` repeats the menu; `while` reads file records.
- **Conditional statements:** `if-else` validates input and checks record matches.
- **Switch statement:** Selects the operation from the menu.
- **Strings:** Stores student name and course.
- **Pointers and file pointers:** `FILE *` is used to access files.
- **File handling:** `fopen`, `fread`, `fwrite`, `fseek`, `fclose`, `remove` and `rename` store and manage records.

## 9. Files
- `main.c` – Complete source code.
- `students.dat` – Created automatically when records are saved.
- `temp.dat` – Temporary file used during deletion.

## 10. How to Compile and Execute
### GCC (Windows / Linux / macOS)
```bash
gcc main.c -o student_manager
```
Run on Windows:
```bash
student_manager.exe
```
Run on Linux/macOS:
```bash
./student_manager
```
The program creates `students.dat` in the current working directory when the first record is added. Keep this file in the same folder when running the program again.

## 11. Sample Test Cases

| Test | Input / Action | Expected Output |
|---|---|---|
| 1 | Add roll 101, name Asha, course CSE, marks 85 | Record added successfully |
| 2 | Add another student with roll 101 | Duplicate roll number message |
| 3 | Display all records after Test 1 | Roll 101 and Asha are displayed |
| 4 | Search roll 101 | Matching record is displayed |
| 5 | Search roll 999 (not saved) | Student record not found |
| 6 | Update roll 101 marks to 90 | Record updated successfully |
| 7 | Delete roll 101 | Record deleted successfully |
| 8 | Enter marks 120 | Invalid marks message |

**Actual Output:** Run each test on your computer and paste your own terminal screenshots/output here. Do not claim a test passed until you have executed it.

## 12. Conclusion
The Student Record Management System demonstrates how basic C programming concepts can be combined to build a useful menu-driven application. Binary file handling allows records to remain available after the program is closed. The project provides practical experience with structures, functions, loops, conditional statements and file operations.

## 13. Limitations and Future Scope
- The program is designed as a simple console application.
- It does not include passwords or multiple user roles.
- Future versions can add sorting, grade calculation, report generation and a graphical interface.

## 14. Team Details
- Team Name: [Enter Team Name]
- Batch: [Enter Batch Number]
- Member 1: [Name – Roll Number]
- Member 2: [Name – Roll Number, if applicable]
- Member 3: [Name – Roll Number, if applicable]
- Member 4: [Name – Roll Number, if applicable]
