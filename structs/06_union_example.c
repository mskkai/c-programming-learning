/*
 * Program: Unions
 * Description: Demonstrates union data type and memory sharing
 * Compile: gcc 06_union_example.c -o 06_union_example
 */

#include <stdio.h>
#include <string.h>

// Example 1: Basic union
union Data {
    int i;
    float f;
    char c;
};

// Example 2: Practical union - Alternative representations
union Number {
    int decimal;
    float floating;
    char binary[4];
};

// Example 3: Union in structures
struct Variant {
    int type;  // 0 for int, 1 for float, 2 for string
    union {
        int intValue;
        float floatValue;
        char stringValue[50];
    } data;
};

int main() {
    printf("===== UNIONS IN C =====\n\n");

    // Example 1: Basic union
    printf("Example 1: Basic Union\n");
    printf("--------------------\n");

    union Data data;

    printf("Size of union Data: %lu bytes\n", sizeof(union Data));
    printf("Size of int: %lu bytes\n", sizeof(int));
    printf("Size of float: %lu bytes\n", sizeof(float));
    printf("Size of char: %lu bytes\n\n", sizeof(char));

    printf("The union uses the size of the largest member: %lu bytes\n\n", 
           sizeof(union Data));

    // Assigning values (overwriting)
    data.i = 10;
    printf("After data.i = 10:\n");
    printf("  data.i = %d\n", data.i);
    printf("  data.f = %f (garbage/corrupted)\n", data.f);
    printf("  data.c = %c\n\n", data.c);

    data.f = 3.14;
    printf("After data.f = 3.14:\n");
    printf("  data.i = %d (corrupted)\n", data.i);
    printf("  data.f = %f\n", data.f);
    printf("  data.c = %c (corrupted)\n\n", data.c);

    data.c = 'A';
    printf("After data.c = 'A':\n");
    printf("  data.i = %d (corrupted)\n", data.i);
    printf("  data.f = %f (corrupted)\n", data.f);
    printf("  data.c = %c\n\n", data.c);

    // Example 2: Comparison with structure
    printf("\nExample 2: Union vs Structure\n");
    printf("-----------------------------\n");

    struct {
        int i;
        float f;
        char c;
    } structData;

    printf("Size of equivalent struct: %lu bytes\n", sizeof(structData));
    printf("Union uses 1/3 of the memory!\n\n");

    printf("Structure memory layout (sum of members):\n");
    printf("  int i    (4 bytes)\n");
    printf("  float f  (4 bytes)\n");
    printf("  char c   (1 byte)\n");
    printf("  Total:   9 bytes\n\n");

    printf("Union memory layout (size of largest):\n");
    printf("  All members share same 4 bytes\n");
    printf("  Total:   4 bytes\n\n");

    // Example 3: Practical use - Number representation
    printf("Example 3: Alternative Representations\n");
    printf("----------------------------------------\n");

    union Number num;
    num.decimal = 65;
    printf("Decimal value: %d\n", num.decimal);
    printf("As float (same memory): %f\n", num.floating);
    printf("As binary (first byte): %d\n", (unsigned char)num.binary[0]);
    printf("Memory shared: changing decimal affects floating point interpretation\n\n");

    // Example 4: Union in structure
    printf("Example 4: Union in Structure (Variant Type)\n");
    printf("---------------------------------------------\n");

    struct Variant var1, var2, var3;

    // First variant: integer
    var1.type = 0;
    var1.data.intValue = 100;
    printf("Variant 1 (type %d): Integer = %d\n", var1.type, var1.data.intValue);

    // Second variant: float
    var2.type = 1;
    var2.data.floatValue = 3.14159;
    printf("Variant 2 (type %d): Float = %f\n", var2.type, var2.data.floatValue);

    // Third variant: string
    var3.type = 2;
    strcpy(var3.data.stringValue, "Hello Union");
    printf("Variant 3 (type %d): String = %s\n\n", var3.type, var3.data.stringValue);

    printf("Each variant variable size: %lu bytes\n", sizeof(var1));
    printf("  (1 int for type + largest union member)\n\n");

    // Example 5: Memory Efficiency
    printf("Example 5: Memory Efficiency\n");
    printf("-----------------------------\n");

    struct PersonFull {
        int age;
        float height;
        char gender;
        int id;
    } personFull;

    union PersonData {
        struct {
            int age;
            float height;
        } physical;
        struct {
            int id;
            char gender;
        } identity;
    } personData;

    printf("Full person struct size: %lu bytes\n", sizeof(personFull));
    printf("Person data union size: %lu bytes\n", sizeof(personData));
    printf("Union saves memory when not all members are used simultaneously\n\n");

    // Example 6: When to use unions
    printf("Example 6: Unions vs Structures\n");
    printf("--------------------------------\n");
    printf("Use UNION when:\n");
    printf("  - Only one member is used at a time\n");
    printf("  - Memory is extremely constrained\n");
    printf("  - Representing hardware registers\n");
    printf("  - Creating variant/polymorphic types\n\n");

    printf("Use STRUCT when:\n");
    printf("  - Multiple members are used together\n");
    printf("  - Data integrity is important\n");
    printf("  - Regular data organization\n");
    printf("  - Most common use case\n\n");

    // Example 7: Tagged union pattern (safer)
    printf("Example 7: Tagged Union (Safer Pattern)\n");
    printf("---------------------------------------\n");

    struct TaggedValue {
        int tag;
        union {
            int iValue;
            float fValue;
            char cValue;
        } value;
    } tagged;

    tagged.tag = 1;
    tagged.value.iValue = 42;
    printf("Tagged value (tag=%d): %d\n", tagged.tag, tagged.value.iValue);

    tagged.tag = 2;
    tagged.value.fValue = 2.71828;
    printf("Tagged value (tag=%d): %f\n\n", tagged.tag, tagged.value.fValue);

    printf("Tagged unions are safer - tag indicates which member to access!\n");

    return 0;
}