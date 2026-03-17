# Structures & Unions - Quick Reference Guide

## Structure Fundamentals

### Definition
```c
struct Student {
    int rollNo;
    char name[50];
    float gpa;
};
```

### Declaration & Initialization
```c
// Simple declaration
struct Student s1;

// With initialization
struct Student s2 = {101, "John", 3.85};

// Using typedef
typedef struct {
    int id;
    char name[50];
} Person;
Person p1 = {1, "Alice"};
```

### Accessing Members
```c
s1.rollNo = 101;
s1.gpa = 3.75;
printf("%s", s1.name);
```

### Memory Size
```c
sizeof(struct Student)  // Total size of all members
```

---

## Nested Structures

### Definition
```c
struct Date {
    int day, month, year;
};

struct Student {
    int id;
    struct Date dob;  // Nested structure
};
```

### Accessing Nested Members
```c
student.dob.day = 15;
student.dob.month = 3;
printf("%d/%d/%d", student.dob.day, student.dob.month, student.dob.year);
```

---

## Passing Structures to Functions

### Pass by Value
```c
void display(struct Student s) {
    printf("%d: %s\n", s.rollNo, s.name);
}
// Changes inside function don't affect original
```

### Pass by Reference (Pointer)
```c
void update(struct Student *s) {
    s->rollNo = 102;  // Arrow operator (->)
    // OR: (*s).rollNo = 102;
}

update(&student1);  // Pass address
```

### Return Structure
```c
struct Student createStudent(int id, char *name) {
    struct Student s;
    s.rollNo = id;
    strcpy(s.name, name);
    return s;
}
```

---

## Arrays of Structures

### Declaration
```c
struct Student students[100];
struct Student students[] = {
    {101, "Alice", 3.85},
    {102, "Bob", 3.72}
};
```

### Accessing Elements
```c
students[0].rollNo = 101;
printf("%s", students[1].name);

for(int i = 0; i < 10; i++) {
    printf("%d\n", students[i].rollNo);
}
```

### Size Calculation
```c
int count = sizeof(students)/sizeof(students[0]);
```

---

## Pointers to Structures

### Declaration
```c
struct Student *ptr;
struct Student student1;
ptr = &student1;  // Address of operator
```

### Accessing Members
```c
ptr->rollNo = 101;      // Arrow operator
(*ptr).gpa = 3.85;      // Dereference first
```

### Dynamic Allocation
```c
struct Student *ptr = (struct Student *)malloc(sizeof(struct Student));
if(ptr != NULL) {
    ptr->rollNo = 101;
    free(ptr);
    ptr = NULL;
}
```

### Array of Pointers
```c
struct Student *students[10];

for(int i = 0; i < 10; i++) {
    students[i] = (struct Student *)malloc(sizeof(struct Student));
}

// Use
students[0]->rollNo = 101;

// Free memory
for(int i = 0; i < 10; i++) {
    free(students[i]);
}
```

---

## Unions

### Definition
```c
union Data {
    int i;
    float f;
    char c;
};
// Size = size of largest member
```

### Key Properties
- **All members share same memory location**
- **Size = largest member size (not sum)**
- **Only one member can hold value at a time**

### Example
```c
union Data data;

data.i = 10;    // 4 bytes
printf("%d\n", data.i);    // 10

data.f = 3.14;  // Overwrites data.i
printf("%f\n", data.f);    // 3.14
printf("%d\n", data.i);    // Garbage value!
```

### Tagged Union (Safe)
```c
struct TaggedValue {
    int tag;  // Indicates which member is valid
    union {
        int iValue;
        float fValue;
    } value;
};

TaggedValue v;
v.tag = 1;
v.value.iValue = 100;  // Safe access
```

---

## Best Practices

| Practice | Benefit |
|----------|---------|
| Use typedef | Simpler declarations |
| Pass by pointer | Avoid copying large structures |
| Initialize members | Prevents undefined values |
| Document structures | Code clarity |
| Free dynamic memory | Prevent memory leaks |
| Use meaningful names | Code readability |
| Check NULL pointers | Avoid crashes |
| Use unions carefully | Only when necessary |

---

## Common Patterns

### Pattern 1: Structure of Arrays
```c
struct DataSet {
    int ids[100];
    char names[100][50];
    float values[100];
};
```

### Pattern 2: Array of Structures
```c
struct Record records[100];
```

### Pattern 3: Linked Structure
```c
struct Node {
    int data;
    struct Node *next;  // Self-referential
};
```

### Pattern 4: Variant Type
```c
struct Value {
    int type;  // 0:int, 1:float, 2:string
    union {
        int i;
        float f;
        char s[50];
    } data;
};
```

---

## Error Checking

### Missing Include
```c
#include <string.h>  // For strcpy
#include <stdlib.h>  // For malloc/free
```

### Null Pointer Check
```c
if(ptr == NULL) {
    printf("Memory allocation failed!\n");
    return 1;
}
```

### Type Mismatch
```c
// Wrong: cannot assign string directly
// s1.name = "John";  // ERROR

// Correct: use strcpy
strcpy(s1.name, "John");
```

---

## Quick Compilation

```bash
# Basic
gcc program.c -o program

# With warnings
gcc -Wall -Wextra program.c -o program

# With debugging
gcc -g program.c -o program
gdb ./program

# Optimized
gcc -O2 program.c -o program
```

---

## Memory Visualization

### Structure Memory Layout
```
struct Student:
[int rollNo]     [char name[50]]              [float gpa]
      4 bytes         50 bytes                   4 bytes
|-----------|--------------------------------|---------|
```

### Union Memory Layout
```
union Data:
[int i]     [float f]     [char c]
  4 bytes     4 bytes      1 byte
|-----------|  (same location, size = 4)
```

---

## Common Mistakes

1. **Forgetting to include headers**
   ```c
   #include <string.h>  // For strcpy, strlen
   ```

2. **Buffer overflow**
   ```c
   // Wrong: name might have 50 bytes
   scanf("%s", name);  // Can overflow!
   // Correct:
   scanf("%49s", name);  // Limit input
   ```

3. **Forgetting free()**
   ```c
   struct Student *p = malloc(sizeof(struct Student));
   free(p);  // Required!
   p = NULL;  // Good practice
   ```

4. **Wrong operator usage**
   ```c
   // Wrong: s->rollNo (s is not a pointer)
   // Correct: s.rollNo (s is a variable)
   ```

---

## Next Steps

1. Practice with different structure combinations
2. Build a project using both structures and functions
3. Optimize using dynamic allocation when needed
4. Learn how to serialize structures to files
5. Study linked lists and trees (uses self-referential structures)

---

📚 For detailed examples, see the C files in this folder!
