/*
 * STUDENT RECORD MANAGEMENT SYSTEM
 * Capstone Project - Programming in C
 *
 * Features:
 * 1. Add a student record
 * 2. Display all records
 * 3. Search by roll number
 * 4. Update a student record
 * 5. Delete a student record
 * 6. Store records permanently in a binary file
 *
 * Concepts: structures, functions, loops, switch, arrays/strings,
 * pointers, file handling, conditional statements.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define FILE_NAME "students.dat"
#define NAME_SIZE 50
#define COURSE_SIZE 30

typedef struct {
    int rollNo;
    char name[NAME_SIZE];
    char course[COURSE_SIZE];
    float marks;
} Student;

void clearInputBuffer(void);
void readLine(char text[], int size);
int rollNumberExists(int rollNo);
void addStudent(void);
void displayStudents(void);
void searchStudent(void);
void updateStudent(void);
void deleteStudent(void);

int main(void) {
    int choice;

    do {
        printf("\n========================================\n");
        printf("   STUDENT RECORD MANAGEMENT SYSTEM\n");
        printf("========================================\n");
        printf("1. Add Student\n");
        printf("2. Display All Students\n");
        printf("3. Search Student\n");
        printf("4. Update Student\n");
        printf("5. Delete Student\n");
        printf("0. Exit\n");
        printf("----------------------------------------\n");
        printf("Enter your choice: ");

        if (scanf("%d", &choice) != 1) {
            printf("Invalid input. Please enter a number.\n");
            clearInputBuffer();
            continue;
        }
        clearInputBuffer();

        switch (choice) {
            case 1: addStudent(); break;
            case 2: displayStudents(); break;
            case 3: searchStudent(); break;
            case 4: updateStudent(); break;
            case 5: deleteStudent(); break;
            case 0: printf("Thank you for using the system!\n"); break;
            default: printf("Invalid choice. Try again.\n");
        }
    } while (choice != 0);

    return 0;
}

void clearInputBuffer(void) {
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF) {
        /* discard extra input */
    }
}

void readLine(char text[], int size) {
    if (fgets(text, size, stdin) != NULL) {
        text[strcspn(text, "\n")] = '\0';
    }
}

int rollNumberExists(int rollNo) {
    FILE *fp = fopen(FILE_NAME, "rb");
    Student s;

    if (fp == NULL) return 0;

    while (fread(&s, sizeof(Student), 1, fp) == 1) {
        if (s.rollNo == rollNo) {
            fclose(fp);
            return 1;
        }
    }
    fclose(fp);
    return 0;
}

void addStudent(void) {
    FILE *fp;
    Student s;

    printf("\n--- Add Student ---\n");
    printf("Enter roll number: ");
    if (scanf("%d", &s.rollNo) != 1 || s.rollNo <= 0) {
        printf("Invalid roll number.\n");
        clearInputBuffer();
        return;
    }
    clearInputBuffer();

    if (rollNumberExists(s.rollNo)) {
        printf("A student with this roll number already exists.\n");
        return;
    }

    printf("Enter student name: ");
    readLine(s.name, NAME_SIZE);
    printf("Enter course: ");
    readLine(s.course, COURSE_SIZE);
    printf("Enter marks (0-100): ");
    if (scanf("%f", &s.marks) != 1 || s.marks < 0 || s.marks > 100) {
        printf("Invalid marks. Marks must be between 0 and 100.\n");
        clearInputBuffer();
        return;
    }
    clearInputBuffer();

    fp = fopen(FILE_NAME, "ab");
    if (fp == NULL) {
        printf("Unable to open data file.\n");
        return;
    }

    if (fwrite(&s, sizeof(Student), 1, fp) == 1)
        printf("Student record added successfully.\n");
    else
        printf("Error while saving the record.\n");

    fclose(fp);
}

void displayStudents(void) {
    FILE *fp = fopen(FILE_NAME, "rb");
    Student s;
    int count = 0;

    printf("\n--- All Student Records ---\n");
    if (fp == NULL) {
        printf("No records found yet.\n");
        return;
    }

    printf("%-10s %-25s %-20s %-10s\n",
           "Roll No.", "Name", "Course", "Marks");
    printf("-------------------------------------------------------------------\n");

    while (fread(&s, sizeof(Student), 1, fp) == 1) {
        printf("%-10d %-25s %-20s %-10.2f\n",
               s.rollNo, s.name, s.course, s.marks);
        count++;
    }

    if (count == 0) printf("No records found.\n");
    fclose(fp);
}

void searchStudent(void) {
    FILE *fp = fopen(FILE_NAME, "rb");
    Student s;
    int rollNo, found = 0;

    printf("\n--- Search Student ---\n");
    printf("Enter roll number to search: ");
    if (scanf("%d", &rollNo) != 1) {
        printf("Invalid input.\n");
        clearInputBuffer();
        if (fp != NULL) fclose(fp);
        return;
    }
    clearInputBuffer();

    if (fp == NULL) {
        printf("No records found yet.\n");
        return;
    }

    while (fread(&s, sizeof(Student), 1, fp) == 1) {
        if (s.rollNo == rollNo) {
            printf("\nRecord Found\n");
            printf("Roll Number: %d\nName: %s\nCourse: %s\nMarks: %.2f\n",
                   s.rollNo, s.name, s.course, s.marks);
            found = 1;
            break;
        }
    }

    if (!found) printf("Student record not found.\n");
    fclose(fp);
}

void updateStudent(void) {
    FILE *fp = fopen(FILE_NAME, "rb+");
    Student s;
    int rollNo, found = 0;

    printf("\n--- Update Student ---\n");
    printf("Enter roll number to update: ");
    if (scanf("%d", &rollNo) != 1) {
        printf("Invalid input.\n");
        clearInputBuffer();
        if (fp != NULL) fclose(fp);
        return;
    }
    clearInputBuffer();

    if (fp == NULL) {
        printf("No records found yet.\n");
        return;
    }

    while (fread(&s, sizeof(Student), 1, fp) == 1) {
        if (s.rollNo == rollNo) {
            printf("Enter new name: ");
            readLine(s.name, NAME_SIZE);
            printf("Enter new course: ");
            readLine(s.course, COURSE_SIZE);
            printf("Enter new marks (0-100): ");
            if (scanf("%f", &s.marks) != 1 || s.marks < 0 || s.marks > 100) {
                printf("Invalid marks. Update cancelled.\n");
                clearInputBuffer();
                fclose(fp);
                return;
            }
            clearInputBuffer();

            fseek(fp, -(long)sizeof(Student), SEEK_CUR);
            if (fwrite(&s, sizeof(Student), 1, fp) == 1)
                printf("Record updated successfully.\n");
            else
                printf("Error while updating the record.\n");

            found = 1;
            break;
        }
    }

    if (!found) printf("Student record not found.\n");
    fclose(fp);
}

void deleteStudent(void) {
    FILE *fp = fopen(FILE_NAME, "rb");
    FILE *temp = fopen("temp.dat", "wb");
    Student s;
    int rollNo, found = 0;

    printf("\n--- Delete Student ---\n");
    printf("Enter roll number to delete: ");
    if (scanf("%d", &rollNo) != 1) {
        printf("Invalid input.\n");
        clearInputBuffer();
        if (fp != NULL) fclose(fp);
        if (temp != NULL) fclose(temp);
        return;
    }
    clearInputBuffer();

    if (fp == NULL) {
        printf("No records found yet.\n");
        if (temp != NULL) fclose(temp);
        remove("temp.dat");
        return;
    }
    if (temp == NULL) {
        printf("Unable to create temporary file.\n");
        fclose(fp);
        return;
    }

    while (fread(&s, sizeof(Student), 1, fp) == 1) {
        if (s.rollNo == rollNo) {
            found = 1;
        } else {
            fwrite(&s, sizeof(Student), 1, temp);
        }
    }

    fclose(fp);
    fclose(temp);

    if (found) {
        if (remove(FILE_NAME) == 0 && rename("temp.dat", FILE_NAME) == 0)
            printf("Student record deleted successfully.\n");
        else
            printf("Could not replace the data file. Check file permissions.\n");
    } else {
        remove("temp.dat");
        printf("Student record not found.\n");
    }
}
