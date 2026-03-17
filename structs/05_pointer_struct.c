/*
 * Program: Pointers to Structures
 * Description: Demonstrates dynamic allocation and pointer operations on structures
 * Compile: gcc 05_pointer_struct.c -o 05_pointer_struct
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Car {
    char make[30];
    char model[30];
    int year;
    float price;
};

int main() {
    printf("===== POINTERS TO STRUCTURES =====\n\n");

    // Method 1: Pointer to static structure
    printf("Method 1: Pointer to Static Structure\n");
    struct Car car1 = {"Toyota", "Camry", 2023, 25000.00};
    struct Car *ptr1 = &car1;

    printf("Using arrow operator (->):\n");
    printf("Make: %s\n", ptr1->make);
    printf("Model: %s\n", ptr1->model);
    printf("Year: %d\n", ptr1->year);
    printf("Price: $%.2f\n\n", ptr1->price);

    printf("Using dereference and dot ((*ptr).member):\n");
    printf("Make: %s\n", (*ptr1).make);
    printf("Model: %s\n", (*ptr1).model);
    printf("Year: %d\n\n", (*ptr1).year);

    // Method 2: Dynamic allocation (single structure)
    printf("Method 2: Dynamic Allocation (Single Structure)\n");
    struct Car *ptr2 = (struct Car *)malloc(sizeof(struct Car));

    if(ptr2 == NULL) {
        printf("Memory allocation failed!\n");
        return 1;
    }

    strcpy(ptr2->make, "Honda");
    strcpy(ptr2->model, "Accord");
    ptr2->year = 2022;
    ptr2->price = 28000.00;

    printf("Dynamically allocated car:\n");
    printf("Make: %s\n", ptr2->make);
    printf("Model: %s\n", ptr2->model);
    printf("Year: %d\n", ptr2->year);
    printf("Price: $%.2f\n\n", ptr2->price);

    free(ptr2);
    ptr2 = NULL;  // Good practice: set to NULL after freeing

    // Method 3: Array of pointers to structures
    printf("Method 3: Array of Pointers (Dynamic)\n");
    int numCars = 3;
    struct Car **carArray = (struct Car **)malloc(numCars * sizeof(struct Car *));

    if(carArray == NULL) {
        printf("Memory allocation failed!\n");
        return 1;
    }

    // Allocate and initialize each car
    struct Car carData[] = {
        {"BMW", "X5", 2023, 75000.00},
        {"Audi", "A4", 2021, 45000.00},
        {"Mercedes", "C-Class", 2023, 55000.00}
    };

    for(int i = 0; i < numCars; i++) {
        carArray[i] = (struct Car *)malloc(sizeof(struct Car));
        if(carArray[i] == NULL) {
            printf("Memory allocation failed!\n");
            return 1;
        }
        *carArray[i] = carData[i];
    }

    printf("Array of pointers to structures:\n");
    for(int i = 0; i < numCars; i++) {
        printf("%d. %s %s (%d) - $%.2f\n",
               i+1,
               carArray[i]->make,
               carArray[i]->model,
               carArray[i]->year,
               carArray[i]->price);
    }

    // Free all allocated memory
    for(int i = 0; i < numCars; i++) {
        free(carArray[i]);
        carArray[i] = NULL;
    }
    free(carArray);
    carArray = NULL;
    printf("\n");

    // Method 4: Pointer arithmetic and linked structures
    printf("Method 4: Pointer Arithmetic\n");
    struct Car cars[] = {
        {"Ford", "Mustang", 2023, 50000.00},
        {"Chevrolet", "Corvette", 2023, 65000.00},
        {"Dodge", "Challenger", 2022, 48000.00}
    };

    struct Car *ptr = cars;  // Points to first element
    int carCount = sizeof(cars) / sizeof(cars[0]);

    printf("Using pointer arithmetic:\n");
    for(int i = 0; i < carCount; i++) {
        printf("%s %s\n", ptr->make, ptr->model);
        ptr++;  // Move to next structure in array
    }
    printf("\n");

    // Method 5: Pointer to pointer
    printf("Method 5: Pointer to Pointer\n");
    struct Car car5 = {"Porsche", "911", 2023, 100000.00};
    struct Car *ptr_car = &car5;
    struct Car **ptr_ptr = &ptr_car;  // Pointer to pointer

    printf("Original value: %s %s\n", ptr_car->make, ptr_car->model);
    printf("Via double pointer: %s %s\n", (*ptr_ptr)->make, (*ptr_ptr)->model);
    printf("\n");

    // Method 6: NULL pointer safety
    printf("Method 6: NULL Pointer Checking\n");
    struct Car *ptr_null = NULL;

    if(ptr_null != NULL) {
        printf("Make: %s\n", ptr_null->make);
    } else {
        printf("Warning: Pointer is NULL!\n");
    }

    // Safe allocation and checking
    struct Car *ptr_safe = (struct Car *)malloc(sizeof(struct Car));
    
    if(ptr_safe != NULL) {
        strcpy(ptr_safe->make, "Tesla");
        strcpy(ptr_safe->model, "Model S");
        ptr_safe->year = 2023;
        ptr_safe->price = 80000.00;
        
        printf("Successfully allocated and initialized\n");
        printf("Car: %s %s\n", ptr_safe->make, ptr_safe->model);
        
        free(ptr_safe);
        ptr_safe = NULL;
    }

    return 0;
}
