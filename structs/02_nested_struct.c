/*
 * Program: Nested Structures
 * Description: Demonstrates structures containing other structures
 * Compile: gcc 02_nested_struct.c -o 02_nested_struct
 */

#include <stdio.h>
#include <string.h>

// Inner structure for address
struct Address {
    char street[50];
    char city[30];
    char state[30];
    int zipCode;
};

// Outer structure for person
struct Person {
    char name[50];
    int age;
    struct Address address;
};

int main() {
    printf("===== NESTED STRUCTURES =====\n\n");

    // Method 1: Initialize with nested members
    struct Person person1 = {
        "John Doe",
        28,
        {"123 Main Street", "New York", "NY", 10001}
    };

    printf("Person Information (Method 1):\n");
    printf("Name: %s\n", person1.name);
    printf("Age: %d\n", person1.age);
    printf("Street: %s\n", person1.address.street);
    printf("City: %s\n", person1.address.city);
    printf("State: %s\n", person1.address.state);
    printf("Zip Code: %d\n\n", person1.address.zipCode);

    // Method 2: Initialize member by member
    struct Person person2;
    
    strcpy(person2.name, "Sarah Williams");
    person2.age = 25;
    
    strcpy(person2.address.street, "456 Oak Avenue");
    strcpy(person2.address.city, "Los Angeles");
    strcpy(person2.address.state, "CA");
    person2.address.zipCode = 90001;

    printf("Person Information (Method 2):\n");
    printf("Name: %s\n", person2.name);
    printf("Age: %d\n", person2.age);
    printf("Full Address: %s, %s, %s %d\n\n", 
           person2.address.street, 
           person2.address.city,
           person2.address.state,
           person2.address.zipCode);

    // Method 3: Modify nested members
    printf("Modifying nested members:\n");
    person1.address.zipCode = 10002;
    strcpy(person1.address.city, "Manhattan");
    printf("Updated address for %s: %s, %s %d\n\n",
           person1.name,
           person1.address.city,
           person1.address.state,
           person1.address.zipCode);

    // Size of nested structure
    printf("Memory Information:\n");
    printf("Size of struct Address: %lu bytes\n", sizeof(struct Address));
    printf("Size of struct Person: %lu bytes\n", sizeof(struct Person));
    printf("Size of char[50]: 50 bytes\n");
    printf("Size of char[30]: 30 bytes\n");
    printf("Size of int: %lu bytes\n\n", sizeof(int));

    return 0;
}
