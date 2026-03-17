/*
 * Program: Passing Structures to Functions
 * Description: Demonstrates three methods of passing structures to functions
 * Compile: gcc 03_struct_functions.c -o 03_struct_functions
 */

#include <stdio.h>
#include <string.h>

struct Student {
    int rollNo;
    char name[50];
    float marks;
};

// Method 1: Pass by value (complete copy)
void displayByValue(struct Student s) {
    printf("Display by Value:\n");
    printf("Roll No: %d, Name: %s, Marks: %.2f\n\n", 
           s.rollNo, s.name, s.marks);
}

// Method 2: Pass by pointer (reference)
void updateByPointer(struct Student *s, float newMarks) {
    printf("Update by Pointer:\n");
    printf("Before update: %.2f\n", s->marks);
    s->marks = newMarks;  // Using arrow operator
    printf("After update: %.2f\n\n", s->marks);
}

// Method 3: Alternative pointer syntax
void modifyByPointer(struct Student *s, int newRoll) {
    printf("Modify by Pointer (Alternative syntax):\n");
    printf("Before: %d\n", (*s).rollNo);  // Dereference pointer
    (*s).rollNo = newRoll;
    printf("After: %d\n\n", (*s).rollNo);
}

// Function returning a structure
struct Student createStudent(int roll, const char *name, float marks) {
    struct Student student;
    student.rollNo = roll;
    strcpy(student.name, name);
    student.marks = marks;
    return student;
}

// Function with array of structures
void displayMultipleStudents(struct Student students[], int count) {
    printf("\nMultiple Students:\n");
    for(int i = 0; i < count; i++) {
        printf("%d. Roll: %d, Name: %s, Marks: %.2f\n",
               i+1, students[i].rollNo, students[i].name, students[i].marks);
    }
    printf("\n");
}

// Function to calculate average marks
float calculateAverage(struct Student students[], int count) {
    float sum = 0;
    for(int i = 0; i < count; i++) {
        sum += students[i].marks;
    }
    return sum / count;
}

int main() {
    printf("===== PASSING STRUCTURES TO FUNCTIONS =====\n\n");

    struct Student student1 = {101, "Alice", 95.5};
    struct Student student2 = {102, "Bob", 87.3};
    struct Student student3 = {103, "Charlie", 92.1};

    // Pass by value (original not modified)
    displayByValue(student1);

    // Pass by pointer (original can be modified)
    updateByPointer(&student2, 88.5);

    // Alternative pointer syntax
    modifyByPointer(&student3, 104);
    printf("New Roll for student3: %d\n\n", student3.rollNo);

    // Creating structure through function
    printf("Creating Student via Function:\n");
    struct Student student4 = createStudent(105, "Diana", 93.8);
    printf("Roll: %d, Name: %s, Marks: %.2f\n\n",
           student4.rollNo, student4.name, student4.marks);

    // Array of structures
    struct Student students[] = {
        {101, "Alice", 95.5},
        {102, "Bob", 87.3},
        {103, "Charlie", 92.1},
        {104, "Diana", 93.8},
        {105, "Eve", 89.2}
    };
    int count = 5;

    displayMultipleStudents(students, count);

    // Calculate average
    float average = calculateAverage(students, count);
    printf("Average Marks: %.2f\n\n", average);

    // Importance of pass by reference
    printf("Comparison of Pass by Value vs Pointer:\n");
    printf("Size of struct: %lu bytes\n", sizeof(struct Student));
    printf("Pass by value copies entire structure\n");
    printf("Pass by pointer only copies pointer (8 bytes on 64-bit)\n");
    printf("For large structures, pointer is more efficient\n");

    return 0;
}
