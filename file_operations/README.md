# C Programming - File Operations (Unit 05)

## Overview
File operations allow you to read from and write to files on disk. This is essential for data persistence, logging, configuration management, and many other applications.

## Table of Contents
1. [Understanding Files](#understanding-files)
2. [Types of Files](#types-of-files)
3. [File Operations - Open, Read, Write, Close](#file-operations---open-read-write-close)
4. [Text Files with fopen/fclose](#text-files-with-fopen-fclose)
5. [Binary Files](#binary-files)
6. [Sequential Access](#sequential-access)
7. [Random Access](#random-access)
8. [Command Line Arguments](#command-line-arguments)
9. [File Error Handling](#file-error-handling)

---

## Understanding Files

In C, a file is treated as a stream of bytes. When you open a file, the operating system creates a file descriptor, and C provides an abstraction called a FILE structure (FILE pointer) to interact with it.

### File Concepts:
- **Stream**: Sequence of bytes flowing to/from a file
- **FILE pointer**: Handle to an open file
- **Current position**: Where the next read/write will occur
- **EOF (End of File)**: Special marker indicating file end

---

## Types of Files

### 1. **Text Files**
- Human-readable format
- Characters encoded as ASCII/UTF-8
- Lines terminated with '\n'
- Platform-dependent line endings (CRLF on Windows, LF on Unix)

### 2. **Binary Files**
- Machine-readable format
- Byte-by-byte data
- No interpretation of special characters
- Exact data representation

### Key Difference:
```
Text File: "Hello" = H e l l o \n
Binary File: Integer 1025 = 01 04 00 00 (4 bytes, little-endian)
```

---

## File Operations - Open, Read, Write, Close

### Opening a File
```c
FILE *ptr = fopen(filename, mode);
```

### File Modes:
| Mode | Purpose | Description |
|------|---------|-------------|
| `"r"` | Read | Open for reading; file must exist |
| `"w"` | Write | Create new or overwrite existing file |
| `"a"` | Append | Open for writing at end of file |
| `"r+"` | Read/Write | Open existing file for both operations |
| `"w+"` | Read/Write | Create or overwrite; read/write allowed |
| `"a+"` | Append/Read | Open or create; append and read |
| `"rb"` | Read Binary | Read binary file |
| `"wb"` | Write Binary | Write binary file |
| `"ab"` | Append Binary | Append to binary file |

### Closing a File
```c
fclose(ptr);  // Flushes buffer and closes file
```

### Example:
```c
FILE *file = fopen("data.txt", "r");
if(file == NULL) {
    printf("Error: Could not open file\n");
    return 1;
}

// ... perform operations ...

fclose(file);  // Always close when done
```

---

## Text Files with fopen/fclose

### Reading from Text Files

**Method 1: Character-by-Character**
```c
int character;
while((character = fgetc(file)) != EOF) {
    putchar(character);  // Process character
}
```

**Method 2: Line-by-Line**
```c
char line[256];
while(fgets(line, sizeof(line), file) != NULL) {
    printf("%s", line);  // fgets includes '\n'
}
```

**Method 3: Formatted Reading**
```c
int id;
char name[50];
float salary;
fscanf(file, "%d %s %f", &id, name, &salary);
```

### Writing to Text Files

**Method 1: Character-by-Character**
```c
fputc('A', file);  // Write single character
```

**Method 2: String Writing**
```c
fputs("Hello World\n", file);  // Write string
```

**Method 3: Formatted Writing**
```c
int id = 101;
char name[] = "John";
float salary = 5000.50;
fprintf(file, "%d %s %.2f\n", id, name, salary);
```

### Example Program Structure:
```c
#include <stdio.h>

int main() {
    FILE *file = fopen("myfile.txt", "w");
    
    if(file == NULL) {
        printf("Error opening file!\n");
        return 1;
    }
    
    fprintf(file, "Name: John\n");
    fprintf(file, "Age: 25\n");
    
    fclose(file);
    return 0;
}
```

---

## Binary Files

Binary files are used for storing non-text data like images, audio, or complex data structures.

### Reading Binary Data
```c
size_t num_read = fread(buffer, element_size, num_elements, file);
```

### Writing Binary Data
```c
size_t num_written = fwrite(data, element_size, num_elements, file);
```

### Parameters:
- `buffer`: Pointer to memory for data
- `element_size`: Size of each element in bytes
- `num_elements`: Number of elements to read/write
- **Returns**: Number of elements successfully processed

### Example: Reading/Writing Structures
```c
struct Student {
    int id;
    char name[50];
    float gpa;
};

struct Student student;

// Writing a structure to binary file
FILE *file = fopen("students.bin", "wb");
fwrite(&student, sizeof(struct Student), 1, file);
fclose(file);

// Reading a structure from binary file
file = fopen("students.bin", "rb");
fread(&student, sizeof(struct Student), 1, file);
fclose(file);
```

### Advantages of Binary Files:
- More compact storage
- Faster read/write operations
- Exact data representation (no conversion)
- Smaller file size
- Better for structured data

---

## Sequential Access

Sequential access means reading/writing files from beginning to end, one record after another.

### Characteristics:
- Start from beginning of file
- Process records in order
- Efficient for reading entire file
- Slower for accessing specific records

### Example:
```c
// Reading sequentially
FILE *file = fopen("data.txt", "r");
int number;

while(fscanf(file, "%d", &number) != EOF) {
    printf("Read: %d\n", number);
}

fclose(file);
```

### Use Cases:
- Processing log files
- Batch processing
- Data import/export
- Entire file analysis

---

## Random Access

Random access allows you to jump to any position in the file directly.

### Key Functions:

**fseek() - Seek to Position**
```c
int fseek(FILE *ptr, long offset, int origin);
```

**Origins:**
- `SEEK_SET` (0): Beginning of file
- `SEEK_CUR` (1): Current position
- `SEEK_END` (2): End of file

**Examples:**
```c
fseek(file, 0, SEEK_SET);           // Go to start
fseek(file, 100, SEEK_SET);         // Go to byte 100
fseek(file, -50, SEEK_END);         // Go 50 bytes before end
fseek(file, 10, SEEK_CUR);          // Move 10 bytes forward
```

**ftell() - Get Current Position**
```c
long position = ftell(file);  // Returns current byte position
```

**rewind() - Go to Beginning**
```c
rewind(file);  // Equivalent to fseek(file, 0, SEEK_SET)
```

### Example: Random Access
```c
FILE *file = fopen("data.bin", "rb");

// Read 5th record (assuming 100 bytes per record)
fseek(file, 4 * 100, SEEK_SET);
struct Record record;
fread(&record, sizeof(struct Record), 1, file);

fclose(file);
```

### Use Cases:
- Database files
- Direct record access
- Skipping unwanted data
- File modification at specific positions
- Last N records in file

---

## Command Line Arguments

Command line arguments allow passing data to your program when running it.

### Function Signature:
```c
int main(int argc, char *argv[])
```

### Parameters:
- `argc`: Argument count (always at least 1)
- `argv`: Array of argument strings
  - `argv[0]`: Program name
  - `argv[1]` ... `argv[argc-1]`: Arguments passed

### Example:
```bash
$ ./program input.txt output.txt 100
```

In the program:
```c
int main(int argc, char *argv[]) {
    // argc = 4
    // argv[0] = "./program"
    // argv[1] = "input.txt"
    // argv[2] = "output.txt"
    // argv[3] = "100"
    
    if(argc < 3) {
        printf("Usage: %s <input_file> <output_file>\n", argv[0]);
        return 1;
    }
    
    printf("Input file: %s\n", argv[1]);
    printf("Output file: %s\n", argv[2]);
    
    return 0;
}
```

### Practical Usage:
```c
int main(int argc, char *argv[]) {
    if(argc != 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }
    
    FILE *file = fopen(argv[1], "r");
    if(file == NULL) {
        printf("Error: Could not open file %s\n", argv[1]);
        return 1;
    }
    
    // Process file...
    
    fclose(file);
    return 0;
}
```

---

## File Error Handling

### Checking for Errors:

**Open Failure**
```c
FILE *file = fopen("nonexistent.txt", "r");
if(file == NULL) {
    printf("Error: File not found\n");
    return 1;
}
```

**Read/Write Errors**
```c
if(fread(buffer, size, count, file) != count) {
    printf("Error: Could not read data\n");
}

if(fwrite(buffer, size, count, file) != count) {
    printf("Error: Could not write data\n");
}
```

**EOF Detection**
```c
int ch = fgetc(file);
if(feof(file)) {
    printf("Reached end of file\n");
}
```

**Error Checking**
```c
if(ferror(file)) {
    printf("An error occurred while reading file\n");
    clearerr(file);  // Clear error flag
}
```

### Best Practices:
1. **Always check return values** of file operations
2. **Close files properly** even if errors occur (use error handling)
3. **Check EOF** before processing data
4. **Use fclose()** to ensure buffers are flushed
5. **Handle file permissions** errors gracefully

### Safe File Operations Pattern:
```c
FILE *file = fopen(filename, "r");

if(file == NULL) {
    perror("fopen");  // Prints system error message
    return 1;
}

if(ferror(file)) {
    fprintf(stderr, "File operation failed\n");
    fclose(file);
    return 1;
}

if(feof(file)) {
    printf("Successfully reached end of file\n");
}

fclose(file);
return 0;
```

---

## Summary of Functions

| Function | Purpose | Text/Binary |
|----------|---------|------------|
| `fopen()` | Open a file | Both |
| `fclose()` | Close a file | Both |
| `fgetc()` | Read one character | Text |
| `fputc()` | Write one character | Text |
| `fgets()` | Read a string/line | Text |
| `fputs()` | Write a string | Text |
| `fscanf()` | Formatted read | Text |
| `fprintf()` | Formatted write | Text |
| `fread()` | Read binary data | Binary |
| `fwrite()` | Write binary data | Binary |
| `fseek()` | Random access - seek | Both |
| `ftell()` | Get current position | Both |
| `rewind()` | Go to beginning | Both |
| `feof()` | Check end of file | Both |
| `ferror()` | Check for errors | Both |

---

## Best Practices

1. **Always validate file operations**
   ```c
   if(file == NULL) { /* handle error */ }
   ```

2. **Use appropriate file modes**
   - `"r"` for input, `"w"` for output, `"a"` for appending

3. **Close files promptly**
   ```c
   fclose(file);  // After operations
   ```

4. **Handle large files efficiently**
   - Use buffers for reading/writing
   - Process in chunks, not entire file at once

5. **Choose correct file type**
   - Text files for human-readable data
   - Binary files for structured/binary data

6. **Use meaningful file names and paths**
   - Clear indication of file type and content
   - Proper naming conventions

7. **Document file formats**
   - Record layout for binary files
   - Expected format for text files

---

## Testing Examples

Refer to the example C programs in this folder:
- `01_text_file_operations.c` - Reading/writing text files
- `02_binary_file_operations.c` - Binary file handling
- `03_sequential_access.c` - Sequential file access
- `04_random_access.c` - Random file access with fseek
- `05_command_line_args.c` - Processing command line arguments
- `06_student_management.c` - Complete file system example
- `07_file_copy_utility.c` - Practical file utility program

Each example can be compiled and run with various test data files.
