/*
 * Program: Sequential File Access
 * Description: Demonstrates sequential reading and processing of files
 * Compile: gcc 03_sequential_access.c -o 03_sequential_access
 * Run: ./03_sequential_access
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>

int main() {
    printf("===== SEQUENTIAL FILE ACCESS =====\n\n");

    // ============ CREATING A DATA FILE ============
    printf("Step 1: CREATING A DATA FILE\n");
    printf("---------------------------\n");

    FILE *file = fopen("numbers.txt", "w");

    if(file == NULL) {
        printf("Error: Could not create file!\n");
        return 1;
    }

    printf("Writing 20 numbers to numbers.txt...\n");

    for(int i = 1; i <= 20; i++) {
        fprintf(file, "%d\n", i * 5);
    }

    fclose(file);
    printf("File created successfully\n\n");

    // ============ SEQUENTIAL READING FROM START ============
    printf("Step 2: SEQUENTIAL READING FROM START\n");
    printf("------------------------------------\n");

    file = fopen("numbers.txt", "r");

    if(file == NULL) {
        printf("Error: Could not open file!\n");
        return 1;
    }

    printf("Reading all numbers sequentially:\n");

    int number;
    int count = 0;
    int sum = 0;

    while(fscanf(file, "%d", &number) != EOF) {
        printf("%d ", number);
        count++;
        sum += number;

        if(count % 10 == 0) {
            printf("\n");
        }
    }

    printf("\n\nTotal numbers read: %d\n", count);
    printf("Sum of all numbers: %d\n", sum);
    printf("Average: %.2f\n\n", (float)sum / count);

    fclose(file);

    // ============ PROCESSING SEQUENTIALLY ============
    printf("Step 3: FILTERING DATA SEQUENTIALLY\n");
    printf("----------------------------------\n");

    file = fopen("numbers.txt", "r");

    if(file == NULL) {
        printf("Error: Could not open file!\n");
        return 1;
    }

    printf("Numbers divisible by 15:\n");

    int divisibleCount = 0;

    while(fscanf(file, "%d", &number) != EOF) {
        if(number % 15 == 0) {
            printf("%d ", number);
            divisibleCount++;
        }
    }

    printf("\nFound: %d numbers\n\n", divisibleCount);

    fclose(file);

    // ============ LINE BY LINE PROCESSING ============
    printf("Step 4: SEQUENTIAL LINE-BY-LINE PROCESSING\n");
    printf("----------------------------------------\n");

    file = fopen("data.txt", "w");

    if(file == NULL) {
        printf("Error: Could not create file!\n");
        return 1;
    }

    printf("Creating a structured data file (data.txt)...\n");

    fprintf(file, "EMPLOYEE RECORDS\n");
    fprintf(file, "ID,Name,Department,Salary\n");
    fprintf(file, "1,Alice Johnson,Engineering,75000\n");
    fprintf(file, "2,Bob Smith,Marketing,65000\n");
    fprintf(file, "3,Charlie Brown,Sales,60000\n");
    fprintf(file, "4,Diana Prince,Engineering,80000\n");
    fprintf(file, "5,Eve Wilson,HR,55000\n");

    fclose(file);

    printf("\nReading line by line from data.txt:\n");
    printf("-----------------------------------\n");

    file = fopen("data.txt", "r");

    if(file == NULL) {
        printf("Error: Could not open file!\n");
        return 1;
    }

    char line[256];
    int lineNo = 0;

    while(fgets(line, sizeof(line), file) != NULL) {
        lineNo++;
        printf("Line %d: %s", lineNo, line);
    }

    printf("\n\nTotal lines: %d\n\n", lineNo);

    fclose(file);

    // ============ SEQUENTIAL MODIFICATION ============
    printf("Step 5: SEQUENTIAL PROCESSING WITH MODIFICATION\n");
    printf("---------------------------------------------\n");

    file = fopen("data.txt", "r");
    FILE *tempFile = fopen("data_temp.txt", "w");

    if(file == NULL || tempFile == NULL) {
        printf("Error: Could not open files!\n");
        return 1;
    }

    printf("Processing data.txt and writing to data_temp.txt...\n");
    printf("(Filtering records with salary > 60000)\n\n");

    char name[50], dept[30];
    int id, salary;
    int filteredCount = 0;

    while(fgets(line, sizeof(line), file) != NULL) {
        // Skip header lines
        if(line[0] == 'I' || line[0] == 'E') {
            fputs(line, tempFile);
            continue;
        }

        // Parse CSV line
        if(sscanf(line, "%d,%[^,],%[^,],%d", &id, name, dept, &salary) == 4) {
            if(salary > 60000) {
                fprintf(tempFile, "%d,%s,%s,%d\n", id, name, dept, salary);
                filteredCount++;
            }
        }
    }

    printf("Written %d employee records with salary > 60000\n\n", filteredCount);

    fclose(file);
    fclose(tempFile);

    // Display filtered results
    printf("Filtered results from data_temp.txt:\n");
    printf("-----------------------------------\n");

    tempFile = fopen("data_temp.txt", "r");

    while(fgets(line, sizeof(line), tempFile) != NULL) {
        printf("%s", line);
    }

    printf("\n");

    fclose(tempFile);

    // ============ ACCUMULATING SEQUENTIAL DATA ============
    printf("Step 6: ACCUMULATING DATA FROM SEQUENTIAL READ\n");
    printf("--------------------------------------------\n");

    file = fopen("numbers.txt", "r");

    if(file == NULL) {
        printf("Error: Could not open file!\n");
        return 1;
    }

    int minVal = INT_MAX;
    int maxVal = INT_MIN;
    sum = 0;
    count = 0;

    while(fscanf(file, "%d", &number) != EOF) {
        if(number < minVal) minVal = number;
        if(number > maxVal) maxVal = number;
        sum += number;
        count++;
    }

    printf("Statistics from numbers.txt:\n");
    printf("Minimum value: %d\n", minVal);
    printf("Maximum value: %d\n", maxVal);
    printf("Sum: %d\n", sum);
    printf("Count: %d\n", count);
    printf("Average: %.2f\n\n", (float)sum / count);

    fclose(file);

    // ============ EOF CHECK ============
    printf("Step 7: EOF DETECTION\n");
    printf("-------------------\n");

    file = fopen("data.txt", "r");

    if(file == NULL) {
        printf("Error: Could not open file!\n");
        return 1;
    }

    printf("Reading file until EOF...\n");

    int charCount = 0;
    while((number = fgetc(file)) != EOF) {
        charCount++;
    }

    if(feof(file)) {
        printf("Reached end of file!\n");
        printf("Total characters read: %d\n\n", charCount);
    }

    fclose(file);

    // ============ SUMMARY ============
    printf("===== SEQUENTIAL ACCESS BENEFITS =====\n");
    printf("- Simple and straightforward\n");
    printf("- Good for processing entire files\n");
    printf("- Efficient for stream processing\n");
    printf("- Natural for log files and text processing\n");
    printf("- Useful for batch operations\n\n");

    printf("===== END OF DEMONSTRATION =====\n");
    printf("Files created: numbers.txt, data.txt, data_temp.txt\n");

    return 0;
}
