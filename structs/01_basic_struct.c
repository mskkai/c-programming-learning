/*
 * Program: Basic Structure Definition and Usage
 * Description: Demonstrates basic structure definition, declaration, and member access
 * Compile: gcc 01_basic_struct.c -o 01_basic_struct
 */

#include <stdio.h>
#include <string.h>

// Structure definition
struct Student {
    int rollNo;
    char name[50];
    float marks;
    char grade;
};

int main() {
    printf("===== BASIC STRUCTURE OPERATIONS =====\n\n");

    // Declaration and initialization
    struct Student student1 = {101, "Alice Johnson", 95.5, 'A'};
    
    printf("Method 1: Initialize while declaration\n");
    printf("Roll No: %d\n", student1.rollNo);
    printf("Name: %s\n", student1.name);
    printf("Marks: %.2f\n", student1.marks);
    printf("Grade: %c\n\n", student1.grade);

    // Declare without initialization
    struct Student student2;
    
    printf("Method 2: Assign values after declaration\n");
    student2.rollNo = 102;
    strcpy(student2.name, "Bob Smith");
    student2.marks = 87.3;
    student2.grade = 'B';
    
    printf("Roll No: %d\n", student2.rollNo);
    printf("Name: %s\n", student2.name);
    printf("Marks: %.2f\n", student2.marks);
    printf("Grade: %c\n\n", student2.grade);

    // Modify structure members
    printf("Method 3: Modifying structure members\n");
    student1.marks = 96.0;
    printf("Updated marks for %s: %.2f\n\n", student1.name, student1.marks);

    // Size of structure
    printf("Memory Information:\n");
    printf("Size of struct Student: %lu bytes\n", sizeof(struct Student));
    printf("Size of int: %lu bytes\n", sizeof(int));
    printf("Size of char[50]: 50 bytes\n");
    printf("Size of float: %lu bytes\n", sizeof(float));
    printf("Size of char: %lu byte\n\n", sizeof(char));

    // Copying structures
    printf("Method 4: Copying entire structure\n");
    struct Student student3 = student1;
    printf("Copied student3 from student1:\n");
    printf("Roll No: %d, Name: %s, Marks: %.2f\n\n", 
           student3.rollNo, student3.name, student3.marks);

    return 0;
}
