# C Programming - Structures (Unit 04)

## Overview
Structures are composite data types in C that allow you to group multiple variables of different types into a single unit. This is useful for organizing related data and improving code readability.

## Table of Contents
1. [Structure Definition](#structure-definition)
2. [Structure Declaration](#structure-declaration)
3. [Accessing Structure Members](#accessing-structure-members)
4. [Nested Structures](#nested-structures)
5. [Passing Structures to Functions](#passing-structures-to-functions)
6. [Arrays of Structures](#arrays-of-structures)
7. [Pointers to Structures](#pointers-to-structures)
8. [Unions](#unions)

---

## Structure Definition

A structure is defined using the `struct` keyword followed by a structure tag and member declarations enclosed in braces.

### Syntax:
```c
struct structureName {
    dataType member1;
    dataType member2;
    // ... more members
};
```

### Example:
```c
struct Student {
    int rollNo;
    char name[50];
    float marks;
};
```

### Key Points:
- The `struct` keyword tells the compiler to create a new data type
- Members are variables inside the structure
- Each member can be of different data types
- Structure definition doesn't allocate memory
- Memory is allocated only when a structure variable is declared

---

## Structure Declaration

Declaring a structure variable creates an instance of the structure type.

### Syntax:
```c
struct structureName variable;
```

### Examples:
```c
// Single variable declaration
struct Student student1;

// Multiple variables declaration
struct Student student1, student2, student3;

// Declaration with initialization
struct Student student1 = {101, "John", 95.5};
```

### Memory Allocation:
The memory allocated to a structure is the sum of all member sizes:
```
sizeof(struct Student) = sizeof(int) + sizeof(char[50]) + sizeof(float)
                      = 4 + 50 + 4 = 58 bytes
```

---

## Accessing Structure Members

Members of a structure are accessed using the dot operator (`.`).

### Syntax:
```c
structVariable.member = value;
dataType result = structVariable.member;
```

### Example:
```c
struct Student student1;
student1.rollNo = 101;
student1.name = "John";  // Note: Use strcpy() for strings
student1.marks = 95.5;

printf("Roll No: %d\n", student1.rollNo);
```

---

## Nested Structures

Structures can contain other structures as members. This allows for hierarchical data organization.

### Syntax:
```c
struct Address {
    char city[20];
    char state[20];
    int zipCode;
};

struct Person {
    char name[50];
    struct Address address;
};
```

### Accessing Nested Members:
```c
struct Person person1;
strcpy(person1.name, "John");
strcpy(person1.address.city, "New York");
person1.address.zipCode = 10001;

printf("City: %s\n", person1.address.city);
```

---

## Passing Structures to Functions

Structures can be passed to functions in three ways:

### 1. **Pass by Value**
```c
void displayStudent(struct Student s) {
    printf("Name: %s\n", s.name);
}
```
- A copy of the structure is passed
- Changes inside the function don't affect the original

### 2. **Pass by Reference (Pointer)**
```c
void updateStudent(struct Student *s) {
    s->rollNo = 102;  // Use arrow operator (->)
}
```
- A pointer to the structure is passed
- Changes affect the original structure
- More efficient for large structures

### 3. **Pass by Address**
```c
void modifyStudent(struct Student *s) {
    (*s).marks = 98.5;  // Dereference pointer first
}
```

### Using Typedef for Convenience:
```c
typedef struct {
    int rollNo;
    char name[50];
    float marks;
} Student;

// Now you can declare: Student student1;
```

---

## Arrays of Structures

You can create arrays of structures to store multiple instances of the same structure type.

### Syntax:
```c
struct structureName arrayName[size];
```

### Example:
```c
struct Student students[100];

// Accessing members
students[0].rollNo = 101;
students[0].marks = 95.5;

// Looping through array
for(int i = 0; i < 100; i++) {
    printf("%d: %s\n", students[i].rollNo, students[i].name);
}
```

### Memory:
```
sizeof(students) = 100 * sizeof(struct Student)
                 = 100 * 58 = 5800 bytes
```

---

## Pointers to Structures

Pointers can point to structures, allowing dynamic memory allocation and better memory management.

### Syntax:
```c
struct structureName *ptr;
```

### Accessing Members Through Pointers:
```c
// Method 1: Arrow operator (->)
ptr->member = value;

// Method 2: Dereference and dot operator
(*ptr).member = value;
```

### Example:
```c
struct Student *student1;

// Dynamic allocation
student1 = (struct Student *)malloc(sizeof(struct Student));

student1->rollNo = 101;
student1->marks = 95.5;

// Free allocated memory
free(student1);
```

### Array of Pointers:
```c
struct Student *students[10];

for(int i = 0; i < 10; i++) {
    students[i] = (struct Student *)malloc(sizeof(struct Student));
}
```

---

## Unions

A union is a data type that allows you to store different data types in the same memory location. Unlike structures, union members share the same memory space.

### Syntax:
```c
union unionName {
    dataType member1;
    dataType member2;
    // ...
};
```

### Key Differences from Structures:
| Property | Structure | Union |
|----------|-----------|-------|
| Memory | Sum of all members | Size of largest member |
| Access | All members simultaneously | One member at a time |
| Usage | Multiple data together | Alternative representations |

### Example:
```c
union Data {
    int i;
    float f;
    char c;
};

sizeof(union Data) = 4 bytes (size of largest member 'int')
sizeof(struct with same members) = 9 bytes
```

### Memory Sharing:
```c
union Data data;
data.i = 10;        // Occupies 4 bytes
data.f = 3.14;      // Overwrites previous value
// data.i is now corrupted
```

### Use Cases for Unions:
- Hardware registers with overlapping bit patterns
- Memory-constrained embedded systems
- Implementing variant/polymorphism without classes

---

## Summary

| Concept | Purpose |
|---------|---------|
| **Structures** | Group related data of different types |
| **Nested Structures** | Create hierarchical data organization |
| **Structure Functions** | Pass and manipulate structure data |
| **Arrays of Structures** | Store multiple instances efficiently |
| **Pointers to Structures** | Dynamic memory and efficient passing |
| **Unions** | Share memory among different data types |

---

## Best Practices

1. **Use typedef** to simplify structure declarations
2. **Pass large structures by pointer** to avoid copying overhead
3. **Initialize members** at declaration time when possible
4. **Document structure purpose** with comments
5. **Use meaningful member names** for code clarity
6. **Consider memory alignment** in large structures
7. **Free dynamically allocated structures** to avoid memory leaks
8. **Use unions carefully** - only when absolutely necessary

---

## Testing Examples

Refer to the example C programs in this folder:
- `01_basic_struct.c` - Basic structure usage
- `02_nested_struct.c` - Nested structures
- `03_struct_functions.c` - Passing structures to functions
- `04_array_struct.c` - Array of structures
- `05_pointer_struct.c` - Pointers to structures
- `06_union_example.c` - Union usage
- `07_complete_example.c` - Complete management system

Each example can be compiled and run for practical understanding.
