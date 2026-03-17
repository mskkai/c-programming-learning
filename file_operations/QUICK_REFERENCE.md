# File Operations - Quick Reference Guide

## File Basics

### Opening a File
```c
FILE *ptr = fopen(filename, mode);

// Check for success
if(ptr == NULL) {
    printf("Error: Could not open file\n");
    return 1;
}
```

### Closing a File
```c
fclose(ptr);  // Always close when done
ptr = NULL;   // Good practice
```

---

## File Modes

| Mode | Purpose | Input | Output |
|------|---------|-------|--------|
| `"r"` | Read | ✓ | ✗ |
| `"w"` | Write | ✗ | ✓ (overwrites) |
| `"a"` | Append | ✗ | ✓ (at end) |
| `"r+"` | Read/Write | ✓ | ✓ |
| `"w+"` | Read/Write | ✗ | ✓ (creates) |
| `"a+"` | Append/Read | ✓ | ✓ (at end) |
| `"rb"` | Binary Read | ✓ | ✗ |
| `"wb"` | Binary Write | ✗ | ✓ |
| `"ab"` | Binary Append | ✗ | ✓ |

---

## Reading Text Files

### Character by Character
```c
int ch;
while((ch = fgetc(file)) != EOF) {
    putchar(ch);
}
```

### String/Line Reading
```c
char line[256];
while(fgets(line, sizeof(line), file) != NULL) {
    printf("%s", line);  // fgets includes '\n'
}
```

### Formatted Reading
```c
int id;
char name[50];
float salary;

fscanf(file, "%d %s %f", &id, name, &salary);

// In loop:
while(fscanf(file, "%d %s %f", &id, name, &salary) == 3) {
    // Process data
}
```

### Until EOF
```c
int number;
while(fscanf(file, "%d", &number) != EOF) {
    printf("%d\n", number);
}

// Alternative:
while(fscanf(file, "%d", &number) == 1) {
    printf("%d\n", number);
}
```

---

## Writing Text Files

### Character by Character
```c
fputc('A', file);
```

### String Writing
```c
fputs("Hello\n", file);
// NO automatic newline
```

### Formatted Writing
```c
fprintf(file, "%d %s %.2f\n", id, name, salary);
```

### Multiple Writes
```c
FILE *file = fopen("data.txt", "w");

fprintf(file, "Header\n");
for(int i = 0; i < 10; i++) {
    fprintf(file, "%d\n", i);
}

fclose(file);
```

---

## Binary File Operations

### Reading Binary Data
```c
struct Student student;
FILE *file = fopen("data.bin", "rb");

size_t read = fread(&student, sizeof(struct Student), 1, file);

if(read == 1) {
    printf("Read successful\n");
}

fclose(file);
```

### Writing Binary Data
```c
struct Student student = {101, "John", 3.85};
FILE *file = fopen("data.bin", "wb");

fwrite(&student, sizeof(struct Student), 1, file);

fclose(file);
```

### Parameters of fread/fwrite
```c
fread(pointer, sizeof_element, number_of_elements, file);
// Returns: number of elements successfully read

fwrite(pointer, sizeof_element, number_of_elements, file);
// Returns: number of elements successfully written
```

### Reading Multiple Records
```c
struct Record record;
FILE *file = fopen("records.bin", "rb");

while(fread(&record, sizeof(struct Record), 1, file) == 1) {
    printf("%d: %s\n", record.id, record.name);
}

fclose(file);
```

---

## Random Access (Seeking)

### fseek() - Move to Position
```c
fseek(file, offset, origin);
// Returns: 0 on success, non-zero on error
```

### Origins
```c
SEEK_SET  // Beginning of file (offset 0)
SEEK_CUR  // Current position
SEEK_END  // End of file
```

### Examples
```c
fseek(file, 0, SEEK_SET);           // Go to start
fseek(file, 100, SEEK_SET);         // Go to byte 100
fseek(file, -50, SEEK_END);         // Go 50 bytes before end
fseek(file, 10, SEEK_CUR);          // Move 10 bytes forward
fseek(file, -20, SEEK_CUR);         // Move 20 bytes backward
```

### ftell() - Get Current Position
```c
long pos = ftell(file);  // Returns current position in bytes
```

### rewind() - Go to Beginning
```c
rewind(file);  // Equivalent to fseek(file, 0, SEEK_SET)
```

### Use Case: Read Specific Record
```c
struct Record record;
int recordIndex = 5;

fseek(file, recordIndex * sizeof(struct Record), SEEK_SET);
fread(&record, sizeof(struct Record), 1, file);
```

---

## File Status Functions

### End of File Check
```c
if(feof(file)) {
    printf("Reached end of file\n");
}
```

### Error Check
```c
if(ferror(file)) {
    printf("Error occurred during file operation\n");
    clearerr(file);  // Clear error flag
}
```

### Combined Check
```c
while(fscanf(file, "%d", &num) == 1) {
    // Process data
    if(ferror(file)) {
        printf("Read error!\n");
        break;
    }
}
```

---

## Sequential vs Random Access

### Sequential Access
```c
// Read entire file in order
FILE *file = fopen("data.txt", "r");

char line[256];
while(fgets(line, sizeof(line), file) != NULL) {
    process(line);
}

fclose(file);
```

### Random Access
```c
// Jump to specific locations
FILE *file = fopen("data.bin", "rb");

// Read 5th record
fseek(file, 4 * sizeof(Record), SEEK_SET);
fread(&record, sizeof(Record), 1, file);

// Read last record
fseek(file, -sizeof(Record), SEEK_END);
fread(&record, sizeof(Record), 1, file);

fclose(file);
```

---

## Command Line Arguments

### Signature
```c
int main(int argc, char *argv[])
```

### Parameters
```c
// argc: number of arguments (including program name)
// argv: array of argument strings

// Example: program input.txt output.txt
// argc = 3
// argv[0] = "program"
// argv[1] = "input.txt"
// argv[2] = "output.txt"
```

### Processing Arguments
```c
int main(int argc, char *argv[]) {
    if(argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    FILE *file = fopen(argv[1], "r");
    if(file == NULL) {
        printf("Error: Cannot open %s\n", argv[1]);
        return 1;
    }

    // Process file
    fclose(file);
    return 0;
}
```

### Converting Arguments
```c
// String to integer
int num = atoi(argv[1]);

// String to float
float val = atof(argv[2]);

// String comparison
if(strcmp(argv[1], "--help") == 0) {
    // Show help
}
```

---

## Common Patterns

### Pattern 1: Copy File
```c
FILE *src = fopen("input.txt", "r");
FILE *dst = fopen("output.txt", "w");

int ch;
while((ch = fgetc(src)) != EOF) {
    fputc(ch, dst);
}

fclose(src);
fclose(dst);
```

### Pattern 2: Count Lines
```c
FILE *file = fopen("file.txt", "r");
int lines = 0;
char line[256];

while(fgets(line, sizeof(line), file) != NULL) {
    lines++;
}

fclose(file);
printf("Total lines: %d\n", lines);
```

### Pattern 3: Search in File
```c
FILE *file = fopen("data.txt", "r");
int id, searchId = 105;
char name[50];
int found = 0;

while(fscanf(file, "%d %s", &id, name) == 2) {
    if(id == searchId) {
        printf("Found: %s\n", name);
        found = 1;
        break;
    }
}

if(!found) {
    printf("Not found\n");
}

fclose(file);
```

### Pattern 4: Append to File
```c
FILE *file = fopen("log.txt", "a");
fprintf(file, "Log entry: %s\n", message);
fclose(file);
```

### Pattern 5: File Size
```c
FILE *file = fopen("data.bin", "rb");
fseek(file, 0, SEEK_END);
long size = ftell(file);

long records = size / sizeof(struct Record);

fclose(file);
```

---

## Error Handling Template

```c
FILE *file = fopen(filename, "r");

if(file == NULL) {
    perror("fopen");  // Prints system error
    return 1;
}

// Perform operations
char buffer[256];
if(fgets(buffer, sizeof(buffer), file) == NULL) {
    if(feof(file)) {
        printf("Reached EOF\n");
    } else if(ferror(file)) {
        perror("fgets");
    }
}

if(fclose(file) != 0) {
    perror("fclose");
    return 1;
}

return 0;
```

---

## Text vs Binary Files

### Text Files
- Human-readable
- Line breaks: `\n` (or `\r\n` on Windows)
- No size calculation needed
- Good for configuration, logs

### Binary Files
- Machine-readable
- Compact size
- Fast read/write
- Exact data representation
- Good for images, databases, structures

### Quick Comparison
```c
// Text mode - write
fprintf(file, "%d\n", 1025);
// Result: "1025\n" (5 characters)

// Binary mode - write
int num = 1025;
fwrite(&num, sizeof(int), 1, file);
// Result: 4 bytes (platform dependent)
```

---

## Best Practices

1. **Always check return values**
   ```c
   if(fopen(...) == NULL) { }
   ```

2. **Always close files**
   ```c
   fclose(file);
   ```

3. **Use appropriate modes**
   - `"r"` for reading
   - `"w"` for writing
   - `"a"` for appending

4. **Use buffers for binary**
   ```c
   unsigned char buffer[4096];
   ```

5. **Check file existence**
   ```c
   FILE *test = fopen("file.txt", "r");
   if(test) {
       fclose(test);
       // File exists
   }
   ```

6. **Handle large files**
   ```c
   // Read in chunks, not entire file
   char buffer[4096];
   while(fread(buffer, 1, sizeof(buffer), file) > 0) {
       // Process buffer
   }
   ```

---

## Common Mistakes

1. **Forgetting to close file**
   ```c
   FILE *f = fopen("file.txt", "r");
   // Do something
   // fclose(f);  // MISSING!
   ```

2. **Wrong file mode**
   ```c
   // Wrong: trying to read from file opened in write mode
   FILE *f = fopen("file.txt", "w");
   char line[256];
   fgets(line, sizeof(line), f);  // ERROR!
   ```

3. **Not checking NULL**
   ```c
   FILE *f = fopen("nonexistent.txt", "r");
   fscanf(f, "%d", &num);  // CRASH! f is NULL
   ```

4. **Buffer overflow**
   ```c
   // Wrong: no limit on input
   fscanf(file, "%s", name);
   
   // Correct: limit to buffer size
   fscanf(file, "%49s", name);  // For char name[50]
   ```

5. **Wrong seek offset**
   ```c
   // Wrong: cast to int may lose data
   fseek(file, offset, SEEK_SET);
   
   // Correct: use long for large files
   fseek(file, (long)offset, SEEK_SET);
   ```

---

## Compilation

```bash
# Basic
gcc program.c -o program

# With standard input/output
gcc program.c -lm -o program

# With all warnings
gcc -Wall -Wextra program.c -o program

# Run
./program input.txt output.txt
```

---

## Next Steps

1. Practice text and binary file I/O
2. Build a database application
3. Create a log processing utility
4. Learn file compression basics
5. Study binary protocols and formats

---

📚 For detailed examples, see the C files in this folder!
