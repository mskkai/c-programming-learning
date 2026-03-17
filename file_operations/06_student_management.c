/*
 * Program: Student Management System with File Operations
 * Description: Complete file-based student database management system
 * Compile: gcc 06_student_management.c -o 06_student_management
 * Run: ./06_student_management
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_STUDENTS 100
#define STUDENT_FILE "students_db.bin"

struct Student {
    int rollNo;
    char name[50];
    char email[50];
    float gpa;
    int semester;
};

// Function to add student to file
void addStudent(struct Student *student) {
    FILE *file = fopen(STUDENT_FILE, "ab");  // Append binary

    if(file == NULL) {
        printf("Error: Could not open file for writing!\n");
        return;
    }

    size_t written = fwrite(student, sizeof(struct Student), 1, file);

    if(written == 1) {
        printf("Student added successfully!\n\n");
    } else {
        printf("Error: Could not write student data!\n\n");
    }

    fclose(file);
}

// Function to display all students
void displayAllStudents() {
    FILE *file = fopen(STUDENT_FILE, "rb");

    if(file == NULL) {
        printf("No student database found. Database will be created on first addition.\n\n");
        return;
    }

    printf("\n===== ALL STUDENTS =====\n\n");
    printf("%-10s %-25s %-30s %-8s %-8s\n",
           "Roll No", "Name", "Email", "GPA", "Semester");
        printf("------------------------------------------------------------\n");

    struct Student student;
    int count = 0;

    while(fread(&student, sizeof(struct Student), 1, file) == 1) {
        printf("%-10d %-25s %-30s %-8.2f %-8d\n",
               student.rollNo, student.name, student.email, 
               student.gpa, student.semester);
        count++;
    }

    printf("\nTotal students: %d\n\n", count);

    fclose(file);
}

// Function to search student by roll number
void searchStudent(int rollNo) {
    FILE *file = fopen(STUDENT_FILE, "rb");

    if(file == NULL) {
        printf("Database file not found!\n\n");
        return;
    }

    struct Student student;
    int found = 0;

    printf("\nSearching for Roll No: %d\n", rollNo);
    printf("------------------------------\n");

    while(fread(&student, sizeof(struct Student), 1, file) == 1) {
        if(student.rollNo == rollNo) {
            printf("Found!\n\n");
            printf("Roll No: %d\n", student.rollNo);
            printf("Name: %s\n", student.name);
            printf("Email: %s\n", student.email);
            printf("GPA: %.2f\n", student.gpa);
            printf("Semester: %d\n\n", student.semester);
            found = 1;
            break;
        }
    }

    if(!found) {
        printf("Student with Roll No %d not found!\n\n", rollNo);
    }

    fclose(file);
}

// Function to find topper (highest GPA)
void findTopper() {
    FILE *file = fopen(STUDENT_FILE, "rb");

    if(file == NULL) {
        printf("Database file not found!\n\n");
        return;
    }

    struct Student student;
    struct Student topper;
    int found = 0;
    float maxGPA = 0;

    printf("\n===== FINDING TOPPER =====\n\n");

    while(fread(&student, sizeof(struct Student), 1, file) == 1) {
        if(student.gpa > maxGPA) {
            maxGPA = student.gpa;
            topper = student;
            found = 1;
        }
    }

    if(found) {
        printf("Topper of the batch:\n");
        printf("Roll No: %d\n", topper.rollNo);
        printf("Name: %s\n", topper.name);
        printf("Email: %s\n", topper.email);
        printf("GPA: %.2f\n\n", topper.gpa);
    } else {
        printf("No students found!\n\n");
    }

    fclose(file);
}

// Function to calculate class statistics
void classStatistics() {
    FILE *file = fopen(STUDENT_FILE, "rb");

    if(file == NULL) {
        printf("Database file not found!\n\n");
        return;
    }

    struct Student student;
    int count = 0;
    float totalGPA = 0;
    float minGPA = 10.0;
    float maxGPA = 0;

    printf("\n===== CLASS STATISTICS =====\n\n");

    while(fread(&student, sizeof(struct Student), 1, file) == 1) {
        count++;
        totalGPA += student.gpa;

        if(student.gpa < minGPA) minGPA = student.gpa;
        if(student.gpa > maxGPA) maxGPA = student.gpa;
    }

    if(count > 0) {
        printf("Total Students: %d\n", count);
        printf("Average GPA: %.2f\n", totalGPA / count);
        printf("Highest GPA: %.2f\n", maxGPA);
        printf("Lowest GPA: %.2f\n\n", minGPA);
    } else {
        printf("No students in database!\n\n");
    }

    fclose(file);
}

// Function to update student GPA
void updateStudentGPA(int rollNo, float newGPA) {
    FILE *file = fopen(STUDENT_FILE, "r+b");

    if(file == NULL) {
        printf("Database file not found!\n\n");
        return;
    }

    struct Student student;
    int found = 0;
    long position = -1;

    printf("\nSearching for student with Roll No: %d\n", rollNo);

    while((position = ftell(file)), fread(&student, sizeof(struct Student), 1, file) == 1) {
        if(student.rollNo == rollNo) {
            found = 1;
            printf("Found! Updating GPA from %.2f to %.2f\n", student.gpa, newGPA);

            // Go back to this record
            fseek(file, position, SEEK_SET);

            // Update GPA
            student.gpa = newGPA;
            fwrite(&student, sizeof(struct Student), 1, file);

            printf("Update successful!\n\n");
            break;
        }
    }

    if(!found) {
        printf("Student not found!\n\n");
    }

    fclose(file);
}

// Function to export to text file
void exportToText() {
    FILE *binFile = fopen(STUDENT_FILE, "rb");
    FILE *textFile = fopen("students_export.txt", "w");

    if(binFile == NULL || textFile == NULL) {
        printf("Error: Could not open files!\n\n");
        return;
    }

    fprintf(textFile, "===== STUDENT DATABASE EXPORT =====\n\n");
    fprintf(textFile, "%-10s %-25s %-30s %-8s %-8s\n",
           "Roll No", "Name", "Email", "GPA", "Semester");
        fprintf(textFile, "------------------------------------------------------------\n");

    struct Student student;
    int count = 0;

    while(fread(&student, sizeof(struct Student), 1, binFile) == 1) {
        fprintf(textFile, "%-10d %-25s %-30s %-8.2f %-8d\n",
               student.rollNo, student.name, student.email,
               student.gpa, student.semester);
        count++;
    }

    fprintf(textFile, "\nTotal students exported: %d\n", count);

    printf("Data exported to students_export.txt\n\n");

    fclose(binFile);
    fclose(textFile);
}

// Function to get file statistics
void fileStatistics() {
    FILE *file = fopen(STUDENT_FILE, "rb");

    if(file == NULL) {
        printf("Database file not found!\n\n");
        return;
    }

    printf("\n===== FILE STATISTICS =====\n\n");

    fseek(file, 0, SEEK_END);
    long fileSize = ftell(file);

    printf("File name: %s\n", STUDENT_FILE);
    printf("File size: %ld bytes\n", fileSize);
    printf("Size per record: %lu bytes\n", sizeof(struct Student));
    printf("Number of records: %ld\n\n", fileSize / sizeof(struct Student));

    fclose(file);
}

// Main menu
void displayMenu() {
    printf("\n===== STUDENT MANAGEMENT SYSTEM =====\n\n");
    printf("1. Add Student\n");
    printf("2. Display All Students\n");
    printf("3. Search Student\n");
    printf("4. Find Topper\n");
    printf("5. Class Statistics\n");
    printf("6. Update GPA\n");
    printf("7. Export to Text\n");
    printf("8. File Statistics\n");
    printf("9. Demonstration Mode\n");
    printf("0. Exit\n");
    printf("\nSelect option: ");
}

// Demonstration mode with sample data
void demonstrationMode() {
    printf("\nLoading sample student data...\n\n");

    // Remove old file for fresh start
    remove(STUDENT_FILE);

    struct Student students[] = {
        {101, "Alice Johnson", "alice@college.edu", 3.95, 4},
        {102, "Bob Smith", "bob@college.edu", 3.72, 4},
        {103, "Charlie Brown", "charlie@college.edu", 3.88, 3},
        {104, "Diana Prince", "diana@college.edu", 3.91, 4},
        {105, "Eve Wilson", "eve@college.edu", 3.65, 3},
        {106, "Frank Miller", "frank@college.edu", 3.79, 4},
        {107, "Grace Lee", "grace@college.edu", 3.82, 2}
    };

    int count = sizeof(students) / sizeof(students[0]);

    for(int i = 0; i < count; i++) {
        addStudent(&students[i]);
    }

    printf("Sample data loaded. Running demonstrations...\n");

    displayAllStudents();
    findTopper();
    classStatistics();
    exportToText();
    fileStatistics();

    printf("Demonstration complete!\n");
}

int main() {
    int choice;
    struct Student student;
    int rollNo;
    float newGPA;

    printf("**** WELCOME TO STUDENT MANAGEMENT SYSTEM ****\n");
    printf("Demonstration program for file operations\n\n");

    while(1) {
        displayMenu();
        scanf("%d", &choice);
        getchar();  // Clear newline from input buffer

        switch(choice) {
            case 1:
                printf("\n===== ADD STUDENT =====\n");
                printf("Roll No: ");
                scanf("%d", &student.rollNo);
                getchar();

                printf("Name: ");
                fgets(student.name, sizeof(student.name), stdin);
                student.name[strcspn(student.name, "\n")] = 0;

                printf("Email: ");
                fgets(student.email, sizeof(student.email), stdin);
                student.email[strcspn(student.email, "\n")] = 0;

                printf("GPA: ");
                scanf("%f", &student.gpa);

                printf("Semester: ");
                scanf("%d", &student.semester);

                addStudent(&student);
                break;

            case 2:
                displayAllStudents();
                break;

            case 3:
                printf("\nEnter Roll No to search: ");
                scanf("%d", &rollNo);
                searchStudent(rollNo);
                break;

            case 4:
                findTopper();
                break;

            case 5:
                classStatistics();
                break;

            case 6:
                printf("\nEnter Roll No: ");
                scanf("%d", &rollNo);
                printf("Enter new GPA: ");
                scanf("%f", &newGPA);
                updateStudentGPA(rollNo, newGPA);
                break;

            case 7:
                exportToText();
                break;

            case 8:
                fileStatistics();
                break;

            case 9:
                demonstrationMode();
                break;

            case 0:
                printf("\nThank you for using Student Management System!\n");
                return 0;

            default:
                printf("\nInvalid option! Please try again.\n");
        }
    }

    return 0;
}
