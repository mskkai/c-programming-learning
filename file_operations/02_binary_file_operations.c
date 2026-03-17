/*
 * Program: Binary File Operations
 * Description: Demonstrates reading and writing binary files with structures
 * Compile: gcc 02_binary_file_operations.c -o 02_binary_file_operations
 * Run: ./02_binary_file_operations
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Structure for student data
struct Student {
    int rollNo;
    char name[50];
    float gpa;
    int semester;
};

int main() {
    printf("===== BINARY FILE OPERATIONS =====\n\n");

    // ============ WRITING BINARY DATA ============
    printf("Step 1: WRITING STRUCTURES TO BINARY FILE\n");
    printf("----------------------------------------\n");

    // Create student data
    struct Student students[] = {
        {101, "Alice Johnson", 3.85, 4},
        {102, "Bob Smith", 3.72, 4},
        {103, "Charlie Brown", 3.91, 3},
        {104, "Diana Prince", 3.88, 4},
        {105, "Eve Wilson", 3.76, 3}
    };

    int count = sizeof(students) / sizeof(students[0]);

    // Open file in binary write mode
    FILE *file = fopen("students.bin", "wb");

    if(file == NULL) {
        printf("Error: Could not create binary file!\n");
        return 1;
    }

    printf("Writing %d student records to students.bin...\n", count);

    // Write records
    size_t written = fwrite(students, sizeof(struct Student), count, file);

    if(written != count) {
        printf("Error: Could not write all records!\n");
        fclose(file);
        return 1;
    }

    printf("Successfully wrote %lu records\n", written);
    fclose(file);
    printf("\n");

    // ============ READING BINARY DATA ============
    printf("Step 2: READING FROM BINARY FILE\n");
    printf("--------------------------------\n");

    file = fopen("students.bin", "rb");

    if(file == NULL) {
        printf("Error: Could not open binary file!\n");
        return 1;
    }

    printf("Reading student records from students.bin...\n");
    printf("%-8s %-20s %-8s %-10s\n",
           "Roll No", "Name", "GPA", "Semester");
    printf("-------------------------------------------\n");

    struct Student student;
    size_t read;
    int totalRead = 0;

    while((read = fread(&student, sizeof(struct Student), 1, file)) == 1) {
        printf("%-8d %-20s %-8.2f %-10d\n",
               student.rollNo, student.name, student.gpa, student.semester);
        totalRead++;
    }

    printf("\nTotal records read: %d\n\n", totalRead);
    fclose(file);

    // ============ READING PARTIAL DATA ============
    printf("Step 3: READING SPECIFIC RECORDS\n");
    printf("-------------------------------\n");

    file = fopen("students.bin", "rb");

    if(file == NULL) {
        printf("Error: Could not open file!\n");
        return 1;
    }

    printf("Reading only the 2nd and 4th records:\n");

    // Move to 2nd record
    fseek(file, 1 * sizeof(struct Student), SEEK_SET);
    fread(&student, sizeof(struct Student), 1, file);
    printf("2nd Record: %d, %s, %.2f\n\n", 
           student.rollNo, student.name, student.gpa);

    // Move to 4th record
    fseek(file, 3 * sizeof(struct Student), SEEK_SET);
    fread(&student, sizeof(struct Student), 1, file);
    printf("4th Record: %d, %s, %.2f\n\n",
           student.rollNo, student.name, student.gpa);

    fclose(file);

    // ============ MODIFYING BINARY DATA ============
    printf("Step 4: MODIFYING BINARY FILE\n");
    printf("----------------------------\n");

    file = fopen("students.bin", "r+b");  // r+b for read and write

    if(file == NULL) {
        printf("Error: Could not open file!\n");
        return 1;
    }

    printf("Modifying the GPA of student at position 0 (from 3.85 to 3.90)...\n");

    // Read first student
    fseek(file, 0, SEEK_SET);
    fread(&student, sizeof(struct Student), 1, file);
    printf("Before: %s - GPA: %.2f\n", student.name, student.gpa);

    // Modify GPA
    student.gpa = 3.90;

    // Write back
    fseek(file, 0, SEEK_SET);
    fwrite(&student, sizeof(struct Student), 1, file);
    printf("After: %s - GPA: %.2f\n\n", student.name, student.gpa);

    fclose(file);

    // ============ VERIFYING MODIFICATIONS ============
    printf("Step 5: VERIFYING MODIFICATIONS\n");
    printf("------------------------------\n");

    file = fopen("students.bin", "rb");

    if(file == NULL) {
        printf("Error: Could not open file!\n");
        return 1;
    }

    printf("Reading all records after modification:\n");
    printf("%-8s %-20s %-8s %-10s\n",
           "Roll No", "Name", "GPA", "Semester");
    printf("-------------------------------------------\n");

    while(fread(&student, sizeof(struct Student), 1, file) == 1) {
        printf("%-8d %-20s %-8.2f %-10d\n",
               student.rollNo, student.name, student.gpa, student.semester);
    }

    fclose(file);
    printf("\n");

    // ============ FILE SIZE ANALYSIS ============
    printf("Step 6: FILE SIZE ANALYSIS\n");
    printf("--------------------------\n");

    file = fopen("students.bin", "rb");

    if(file == NULL) {
        printf("Error: Could not open file!\n");
        return 1;
    }

    fseek(file, 0, SEEK_END);
    long fileSize = ftell(file);

    printf("Binary file size: %ld bytes\n", fileSize);
    printf("Size per student record: %lu bytes\n", sizeof(struct Student));
    printf("Number of records: %ld\n", fileSize / sizeof(struct Student));
    printf("\nMemory breakdown of struct Student:\n");
    printf("  int rollNo: %lu bytes\n", sizeof(int));
    printf("  char[50] name: 50 bytes\n");
    printf("  float gpa: %lu bytes\n", sizeof(float));
    printf("  int semester: %lu bytes\n", sizeof(int));
    printf("  Total: %lu bytes\n\n", sizeof(struct Student));

    fclose(file);

    // ============ COUNTING RECORDS ============
    printf("Step 7: COUNTING RECORDS\n");
    printf("------------------------\n");

    file = fopen("students.bin", "rb");

    if(file == NULL) {
        printf("Error: Could not open file!\n");
        return 1;
    }

    fseek(file, 0, SEEK_END);
    long totalRecords = ftell(file) / sizeof(struct Student);

    printf("Total records in file: %ld\n\n", totalRecords);

    fclose(file);

    // ============ SEARCHING IN BINARY FILE ============
    printf("Step 8: SEARCHING IN BINARY FILE\n");
    printf("--------------------------------\n");

    file = fopen("students.bin", "rb");

    if(file == NULL) {
        printf("Error: Could not open file!\n");
        return 1;
    }

    int searchRoll = 104;
    int found = 0;

    printf("Searching for Roll No: %d\n", searchRoll);

    while(fread(&student, sizeof(struct Student), 1, file) == 1) {
        if(student.rollNo == searchRoll) {
            printf("Found!\n");
            printf("Name: %s\n", student.name);
            printf("GPA: %.2f\n", student.gpa);
            printf("Semester: %d\n\n", student.semester);
            found = 1;
            break;
        }
    }

    if(!found) {
        printf("Roll No %d not found!\n\n", searchRoll);
    }

    fclose(file);

    printf("===== END OF DEMONSTRATION =====\n");
    printf("Binary file created: students.bin\n");

    return 0;
}
