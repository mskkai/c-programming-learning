/*
 * Program: Text File Operations
 * Description: Demonstrates reading and writing text files with various methods
 * Compile: gcc 01_text_file_operations.c -o 01_text_file_operations
 * Run: ./01_text_file_operations
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main() {
    printf("===== TEXT FILE OPERATIONS =====\n\n");

    // ============ WRITING TEXT FILES ============
    printf("Step 1: WRITING TO TEXT FILE\n");
    printf("-----------------------------\n");

    FILE *writeFile = fopen("sample.txt", "w");

    if(writeFile == NULL) {
        printf("Error: Could not create file!\n");
        return 1;
    }

    printf("Writing data to file using fprintf()...\n");

    // Method 1: Using fprintf (formatted output)
    fprintf(writeFile, "====== STUDENT DATABASE ======\n");
    fprintf(writeFile, "Roll No | Name           | Marks\n");
    fprintf(writeFile, "--------|----------------|-------\n");
    fprintf(writeFile, "%7d | %-14s | %.1f\n", 101, "Alice Johnson", 95.5);
    fprintf(writeFile, "%7d | %-14s | %.1f\n", 102, "Bob Smith", 87.3);
    fprintf(writeFile, "%7d | %-14s | %.1f\n", 103, "Charlie Brown", 92.1);
    fprintf(writeFile, "%7d | %-14s | %.1f\n", 104, "Diana Prince", 88.9);

    // Method 2: Using fputs (string output)
    fputs("\n", writeFile);
    fputs("Additional Information:\n", writeFile);
    fputs("This file contains student records.\n", writeFile);
    fputs("Created by C Text File Program\n", writeFile);

    fclose(writeFile);
    printf("File written successfully!\n\n");

    // ============ READING TEXT FILES ============
    printf("Step 2: READING FROM TEXT FILE\n");
    printf("------------------------------\n");

    FILE *readFile = fopen("sample.txt", "r");

    if(readFile == NULL) {
        printf("Error: Could not open file for reading!\n");
        return 1;
    }

    printf("Method 1: Reading Line by Line\n");
    printf("----------------------------------------\n");

    char line[256];
    int lineCount = 0;

    while(fgets(line, sizeof(line), readFile) != NULL) {
        printf("%d: %s", ++lineCount, line);  // fgets includes \n
    }

    printf("\nTotal lines read: %d\n\n", lineCount);

    // Reset file pointer to beginning
    rewind(readFile);

    printf("Method 2: Reading Character by Character\n");
    printf("----------------------------------------\n");

    int charCount = 0;
    int ch;

    printf("First 100 characters: ");
    while((ch = fgetc(readFile)) != EOF && charCount < 100) {
        if(ch == '\n') {
            printf("\\n");  // Show newline as \n
        } else {
            printf("%c", ch);
        }
        charCount++;
    }
    printf("\n(Total: %d characters)\n\n", charCount);

    fclose(readFile);

    // ============ APPENDING TO FILE ============
    printf("Step 3: APPENDING TO FILE\n");
    printf("-------------------------\n");

    FILE *appendFile = fopen("sample.txt", "a");

    if(appendFile == NULL) {
        printf("Error: Could not open file for appending!\n");
        return 1;
    }

    printf("Appending new data...\n");
    fputs("\n===== ADDITIONAL RECORDS =====\n", appendFile);
    fprintf(appendFile, "%7d | %-14s | %.1f\n", 105, "Eve Wilson", 93.7);
    fprintf(appendFile, "%7d | %-14s | %.1f\n", 106, "Frank Miller", 85.2);

    fclose(appendFile);
    printf("Data appended successfully!\n\n");

    // ============ READING UPDATED FILE ============
    printf("Step 4: READING UPDATED FILE CONTENT\n");
    printf("------------------------------------\n");

    readFile = fopen("sample.txt", "r");

    if(readFile == NULL) {
        printf("Error: Could not open file!\n");
        return 1;
    }

    printf("Complete file content:\n");
    printf("======================\n");

    while(fgets(line, sizeof(line), readFile) != NULL) {
        printf("%s", line);
    }

    fclose(readFile);
    printf("\n");

    // ============ COPYING FILE CONTENT ============
    printf("Step 5: COPYING FILE CONTENT\n");
    printf("----------------------------\n");

    FILE *sourceFile = fopen("sample.txt", "r");
    FILE *destFile = fopen("sample_copy.txt", "w");

    if(sourceFile == NULL || destFile == NULL) {
        printf("Error: Could not open files!\n");
        return 1;
    }

    printf("Copying sample.txt to sample_copy.txt...\n");

    int byteCopied = 0;
    while((ch = fgetc(sourceFile)) != EOF) {
        fputc(ch, destFile);
        byteCopied++;
    }

    printf("Copied %d bytes\n\n", byteCopied);

    fclose(sourceFile);
    fclose(destFile);

    // ============ FILE STATISTICS ============
    printf("Step 6: FILE STATISTICS\n");
    printf("----------------------\n");

    readFile = fopen("sample.txt", "r");

    if(readFile == NULL) {
        printf("Error: Could not open file!\n");
        return 1;
    }

    int lines = 0, words = 0, characters = 0;
    char buffer[256];

    while(fgets(buffer, sizeof(buffer), readFile) != NULL) {
        lines++;
        characters += strlen(buffer);

        // Count words (simple method: count spaces + 1)
        for(int i = 0; buffer[i] != '\0'; i++) {
            if(buffer[i] == ' ' || buffer[i] == '\t') {
                words++;
            }
        }
    }

    printf("File: sample.txt\n");
    printf("Lines: %d\n", lines);
    printf("Words: %d\n", words);
    printf("Characters: %d\n\n", characters);

    fclose(readFile);

    // ============ FINDING & READING SPECIFIC DATA ============
    printf("Step 7: SEARCHING FOR DATA IN FILE\n");
    printf("----------------------------------\n");

    readFile = fopen("sample.txt", "r");

    if(readFile == NULL) {
        printf("Error: Could not open file!\n");
        return 1;
    }

    printf("Searching for records with marks > 90.0\n");
    printf("Found:\n");

    int rollNo;
    char name[50];
    float marks;
    int foundCount = 0;

    while(fscanf(readFile, "%d %s %f", &rollNo, name, &marks) == 3) {
        if(marks > 90.0) {
            printf("Roll No: %d, Name: %s, Marks: %.1f\n", rollNo, name, marks);
            foundCount++;
        }
    }

    printf("Total found: %d\n\n", foundCount);

    fclose(readFile);

    printf("===== END OF DEMONSTRATION =====\n");
    printf("Files created: sample.txt, sample_copy.txt\n");

    return 0;
}
