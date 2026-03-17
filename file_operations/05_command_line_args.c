/*
 * Program: Command Line Arguments
 * Description: Demonstrates processing command line arguments
 * Compile: gcc 05_command_line_args.c -o 05_command_line_args
 * Run: ./05_command_line_args [arguments...]
 * 
 * Examples:
 * ./05_command_line_args hello world
 * ./05_command_line_args --help
 * ./05_command_line_args input.txt output.txt
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// Function to display usage information
void displayUsage(const char *programName) {
    printf("Usage: %s [OPTION] [FILE1] [FILE2]\n", programName);
    printf("\nOptions:\n");
    printf("  --help          Display this help message\n");
    printf("  --version       Display version information\n");
    printf("  --count         Count arguments and tokens\n");
    printf("  --echo          Echo all arguments\n");
    printf("\nExamples:\n");
    printf("  %s --help\n", programName);
    printf("  %s file1.txt file2.txt\n", programName);
    printf("  %s --echo hello world\n", programName);
}

// Function to count arguments and tokens
void countArguments(int argc, char *argv[]) {
    printf("\n===== ARGUMENT ANALYSIS =====\n");
    printf("Total arguments: %d\n\n", argc);

    int totalChars = 0;
    int totalTokens = 0;

    for(int i = 0; i < argc; i++) {
        int length = strlen(argv[i]);
        totalChars += length;

        // Count tokens (words) in argument
        int tokens = 0;
        char tempStr[256];
        strcpy(tempStr, argv[i]);

        char *token = strtok(tempStr, " ");
        while(token != NULL) {
            tokens++;
            token = strtok(NULL, " ");
        }

        printf("argv[%d]: \"%s\"\n", i, argv[i]);
        printf("  Length: %d characters\n", length);
        printf("  Tokens: %d\n\n", tokens);

        totalTokens += tokens;
    }

    printf("Total characters: %d\n", totalChars);
    printf("Total tokens: %d\n\n", totalTokens);
}

// Function to echo arguments
void echoArguments(int argc, char *argv[]) {
    printf("\n===== ECHOING ARGUMENTS =====\n\n");

    printf("Program: %s\n\n", argv[0]);

    if(argc == 1) {
        printf("No additional arguments provided.\n\n");
        return;
    }

    printf("Arguments provided:\n");
    for(int i = 1; i < argc; i++) {
        printf("%d. %s\n", i, argv[i]);
    }

    printf("\nCombined: ");
    for(int i = 1; i < argc; i++) {
        printf("%s", argv[i]);
        if(i < argc - 1) printf(" ");
    }
    printf("\n\n");
}

// Function to process file arguments
void processFileArguments(int argc, char *argv[]) {
    printf("\n===== FILE ARGUMENT PROCESSING =====\n\n");

    if(argc < 2) {
        printf("Error: No input file specified\n");
        printf("Usage: program <input_file> [output_file]\n\n");
        return;
    }

    const char *inputFile = argv[1];
    const char *outputFile = (argc >= 3) ? argv[2] : "output.txt";

    printf("Input file: %s\n", inputFile);
    printf("Output file: %s\n\n", outputFile);

    // Try to open input file
    FILE *inFile = fopen(inputFile, "r");

    if(inFile == NULL) {
        printf("Error: Cannot open input file '%s'\n\n", inputFile);
        return;
    }

    FILE *outFile = fopen(outputFile, "w");

    if(outFile == NULL) {
        printf("Error: Cannot create output file '%s'\n\n", outputFile);
        fclose(inFile);
        return;
    }

    int lineCount = 0;
    int charCount = 0;
    char line[256];

    while(fgets(line, sizeof(line), inFile) != NULL) {
        lineCount++;
        charCount += strlen(line);
        fputs(line, outFile);
    }

    printf("File processing completed:\n");
    printf("Lines read: %d\n", lineCount);
    printf("Characters read: %d\n\n", charCount);

    fclose(inFile);
    fclose(outFile);
}

// Function to demonstrate numeric argument conversion
void processNumericArguments(int argc, char *argv[]) {
    printf("\n===== NUMERIC ARGUMENT PROCESSING =====\n\n");

    if(argc < 2) {
        printf("Please provide numbers as arguments\n");
        printf("Example: program 10 20 30\n\n");
        return;
    }

    int sum = 0;
    int product = 1;
    int count = 0;

    printf("Processing numeric arguments:\n");

    for(int i = 1; i < argc; i++) {
        char *arg = argv[i];
        int isNumeric = 1;

        // Check if argument is numeric
        for(int j = 0; arg[j] != '\0'; j++) {
            if(!isdigit(arg[j]) && arg[j] != '-') {
                isNumeric = 0;
                break;
            }
        }

        if(isNumeric) {
            int num = atoi(arg);
            printf("%d. %d\n", i, num);
            sum += num;
            product *= num;
            count++;
        } else {
            printf("%d. \"%s\" (not a number)\n", i, arg);
        }
    }

    if(count > 0) {
        printf("\nStatistics:\n");
        printf("Sum: %d\n", sum);
        printf("Product: %d\n", product);
        printf("Average: %.2f\n", (float)sum / count);
    }

    printf("\n");
}

int main(int argc, char *argv[]) {
    printf("===== COMMAND LINE ARGUMENTS DEMONSTRATION =====\n");
    printf("Program: %s\n", argv[0]);
    printf("Total arguments received: %d\n\n", argc);

    // No arguments - show help
    if(argc == 1) {
        printf("No arguments provided.\n\n");
        displayUsage(argv[0]);
        printf("\nRunning default demonstration...\n");
        goto default_demo;
    }

    // Parse arguments
    for(int i = 1; i < argc; i++) {
        if(strcmp(argv[i], "--help") == 0 || strcmp(argv[i], "-h") == 0) {
            displayUsage(argv[0]);
            return 0;
        }
        else if(strcmp(argv[i], "--version") == 0 || strcmp(argv[i], "-v") == 0) {
            printf("Program version: 1.0\n");
            printf("Compiled: %s %s\n\n", __DATE__, __TIME__);
            return 0;
        }
        else if(strcmp(argv[i], "--count") == 0) {
            countArguments(argc, argv);
            return 0;
        }
        else if(strcmp(argv[i], "--echo") == 0) {
            echoArguments(argc, argv);
            return 0;
        }
    }

    // If first argument is a file, try to process it
    if(argc >= 2) {
        FILE *checkFile = fopen(argv[1], "r");
        if(checkFile != NULL) {
            fclose(checkFile);
            processFileArguments(argc, argv);
            return 0;
        }
    }

    // Try to process as numeric arguments
    processNumericArguments(argc, argv);
    return 0;

default_demo:
    printf("\n===== DEFAULT DEMONSTRATION =====\n\n");

    printf("Example 1: Argument Information\n");
    printf("-------------------------------\n");
    printf("argc = %d\n", argc);
    printf("argv[0] (program name) = %s\n\n", argv[0]);

    printf("Example 2: All Arguments\n");
    printf("------------------------\n");
    for(int i = 0; i < argc; i++) {
        printf("argv[%d] = \"%s\"\n", i, argv[i]);
    }

    printf("\n===== COMMON USE CASES =====\n");
    printf("1. Configuration parameters\n");
    printf("   program config.ini\n\n");
    printf("2. Input/Output files\n");
    printf("   program input.txt output.txt\n\n");
    printf("3. Options\n");
    printf("   program --verbose --debug\n\n");
    printf("4. Mixed arguments\n");
    printf("   program --input data.txt --output result.txt --verbose\n\n");

    return 0;
}
