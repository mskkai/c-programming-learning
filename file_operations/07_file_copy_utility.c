/*
 * Program: File Copy Utility
 * Description: Complete file copy utility with multiple modes
 * Compile: gcc 07_file_copy_utility.c -o 07_file_copy_utility
 * Run: ./07_file_copy_utility <source> <destination> [mode]
 * 
 * Modes:
 *   text    - Copy as text file (default)
 *   binary  - Copy as binary file
 *   verbose - Show progress information
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define BUFFER_SIZE 4096

typedef struct {
    char sourceFile[256];
    char destFile[256];
    int isBinary;
    int isVerbose;
    long bytesCopied;
    long fileSize;
    int progress;
} CopyOptions;

// Function to display usage information
void displayUsage(const char *program) {
    printf("File Copy Utility\n\n");
    printf("Usage: %s <source> <destination> [options]\n\n", program);
    printf("Options:\n");
    printf("  binary    - Copy as binary file (default: text)\n");
    printf("  verbose   - Show detailed progress information\n\n");
    printf("Examples:\n");
    printf("  %s input.txt output.txt\n", program);
    printf("  %s image.jpg backup.jpg binary\n", program);
    printf("  %s data.bin copy.bin binary verbose\n\n", program);
}

// Function to get file size
long getFileSize(const char *filename) {
    FILE *file = fopen(filename, "rb");
    if(file == NULL) return -1;

    fseek(file, 0, SEEK_END);
    long size = ftell(file);
    fclose(file);

    return size;
}

// Function to copy text files
int copyTextFile(CopyOptions *opts) {
    FILE *source = fopen(opts->sourceFile, "r");
    FILE *dest = fopen(opts->destFile, "w");

    if(source == NULL) {
        printf("Error: Cannot open source file '%s'\n", opts->sourceFile);
        return 0;
    }

    if(dest == NULL) {
        printf("Error: Cannot create destination file '%s'\n", opts->destFile);
        fclose(source);
        return 0;
    }

    if(opts->isVerbose) {
        printf("Copying in TEXT mode\n");
        printf("Source: %s\n", opts->sourceFile);
        printf("Destination: %s\n\n", opts->destFile);
    }

    int ch;
    long lineCount = 0;

    while((ch = fgetc(source)) != EOF) {
        fputc(ch, dest);
        opts->bytesCopied++;

        // Count lines for progress
        if(ch == '\n') lineCount++;

        // Progress update every 100 lines
        if(opts->isVerbose && lineCount % 100 == 0) {
            printf("Processed %ld lines (%ld bytes)\n", lineCount, opts->bytesCopied);
        }
    }

    fclose(source);
    fclose(dest);

    if(opts->isVerbose) {
        printf("\nText copy completed!\n");
        printf("Total lines: %ld\n", lineCount);
        printf("Total bytes: %ld\n\n", opts->bytesCopied);
    }

    return 1;
}

// Function to copy binary files with progress bar
int copyBinaryFile(CopyOptions *opts) {
    FILE *source = fopen(opts->sourceFile, "rb");
    FILE *dest = fopen(opts->destFile, "wb");

    if(source == NULL) {
        printf("Error: Cannot open source file '%s'\n", opts->sourceFile);
        return 0;
    }

    if(dest == NULL) {
        printf("Error: Cannot create destination file '%s'\n", opts->destFile);
        fclose(source);
        return 0;
    }

    if(opts->isVerbose) {
        printf("Copying in BINARY mode\n");
        printf("Source: %s\n", opts->sourceFile);
        printf("Destination: %s\n", opts->destFile);
        printf("File size: %ld bytes\n\n", opts->fileSize);
    }

    unsigned char buffer[BUFFER_SIZE];
    size_t bytesRead;
    int lastProgress = 0;

    while((bytesRead = fread(buffer, 1, BUFFER_SIZE, source)) > 0) {
        if(fwrite(buffer, 1, bytesRead, dest) != bytesRead) {
            printf("\nError: Failed to write to destination file\n");
            fclose(source);
            fclose(dest);
            return 0;
        }

        opts->bytesCopied += bytesRead;

        // Calculate and display progress
        if(opts->isVerbose && opts->fileSize > 0) {
            int progress = (opts->bytesCopied * 100) / opts->fileSize;

            if(progress != lastProgress) {
                lastProgress = progress;
                printf("\rProgress: [");

                // Draw progress bar
                int barWidth = 40;
                int filled = (progress * barWidth) / 100;

                for(int i = 0; i < barWidth; i++) {
                    printf("%c", i < filled ? '#' : '-');
                }

                printf("] %d%% (%ld/%ld bytes)", 
                       progress, opts->bytesCopied, opts->fileSize);
                fflush(stdout);
            }
        }
    }

    fclose(source);
    fclose(dest);

    if(opts->isVerbose) {
        printf("\n\nBinary copy completed!\n");
        printf("Total bytes copied: %ld\n\n", opts->bytesCopied);
    }

    return 1;
}

// Function to generate summary
void generateSummary(CopyOptions *opts, int success, clock_t elapsed) {
    if(!success) return;

    printf("===== COPY SUMMARY =====\n\n");
    printf("Source: %s\n", opts->sourceFile);
    printf("Destination: %s\n", opts->destFile);
    printf("Mode: %s\n", opts->isBinary ? "Binary" : "Text");
    printf("Bytes copied: %ld\n", opts->bytesCopied);

    // Calculate speed
    double seconds = (double)elapsed / CLOCKS_PER_SEC;
    if(seconds > 0) {
        double speed = opts->bytesCopied / (1024 * seconds);  // KB/s
        printf("Speed: %.2f KB/s\n", speed);
        printf("Time: %.2f seconds\n", seconds);
    }

    printf("\n");
}

// Function to verify copy
int verifyCopy(const char *source, const char *dest, int isBinary) {
    FILE *src = fopen(source, "rb");
    FILE *drc = fopen(dest, "rb");

    if(src == NULL || drc == NULL) {
        if(src) fclose(src);
        if(drc) fclose(drc);
        return 0;
    }

    int match = 1;
    int byte1, byte2;

    while((byte1 = fgetc(src)) != EOF && (byte2 = fgetc(drc)) != EOF) {
        if(byte1 != byte2) {
            match = 0;
            break;
        }
    }

    // Check if one file is longer
    if(fgetc(src) != EOF || fgetc(drc) != EOF) {
        match = 0;
    }

    fclose(src);
    fclose(drc);

    return match;
}

int main(int argc, char *argv[]) {
    printf("**** FILE COPY UTILITY ****\n");
    printf("Practical file operations demonstration\n\n");

    if(argc < 3) {
        displayUsage(argv[0]);
        return 1;
    }

    // Parse arguments
    CopyOptions opts;
    strcpy(opts.sourceFile, argv[1]);
    strcpy(opts.destFile, argv[2]);
    opts.isBinary = 0;  // Default: text mode
    opts.isVerbose = 0;
    opts.bytesCopied = 0;

    for(int i = 3; i < argc; i++) {
        if(strcmp(argv[i], "binary") == 0) {
            opts.isBinary = 1;
        }
        else if(strcmp(argv[i], "text") == 0) {
            opts.isBinary = 0;
        }
        else if(strcmp(argv[i], "verbose") == 0) {
            opts.isVerbose = 1;
        }
    }

    // Check if source file exists
    opts.fileSize = getFileSize(opts.sourceFile);
    if(opts.fileSize < 0) {
        printf("Error: Source file '%s' not found or cannot be read\n", opts.sourceFile);
        return 1;
    }

    if(opts.isVerbose) {
        printf("Source file size: %ld bytes\n\n", opts.fileSize);
    }

    // Perform copy
    clock_t startTime = clock();

    int success;
    if(opts.isBinary) {
        success = copyBinaryFile(&opts);
    } else {
        success = copyTextFile(&opts);
    }

    clock_t endTime = clock();
    clock_t elapsed = endTime - startTime;

    if(!success) {
        printf("Error: Copy operation failed\n");
        return 1;
    }

    // Generate summary
    generateSummary(&opts, success, elapsed);

    // Verify copy
    if(opts.isVerbose) {
        printf("Verifying copy integrity...\n");

        if(verifyCopy(opts.sourceFile, opts.destFile, opts.isBinary)) {
            printf("Verification passed: Files are identical\n\n");
        } else {
            printf("Warning: Files may not be identical\n\n");
        }
    }

    printf("File copy completed successfully!");
    printf("\nSource: %s (%ld bytes)\n", opts.sourceFile, opts.bytesCopied);
    printf("Destination: %s\n\n", opts.destFile);

    return 0;
}
