/*
 * Program: Arrays of Structures
 * Description: Demonstrates working with arrays of structures
 * Compile: gcc 04_array_struct.c -o 04_array_struct
 */

#include <stdio.h>
#include <string.h>

struct Book {
    int bookID;
    char title[100];
    char author[50];
    float price;
    int pages;
};

// Function to display all books
void displayAllBooks(struct Book books[], int count) {
    printf("\n===== LIBRARY INVENTORY =====\n\n");
    printf("%-8s %-40s %-25s %-10s %-8s\n",
           "Book ID", "Title", "Author", "Price", "Pages");
    printf("--------------------------------------------------------------------------------\n");
    
    for(int i = 0; i < count; i++) {
        printf("%-8d %-40s %-25s $%-9.2f %-8d\n",
               books[i].bookID,
               books[i].title,
               books[i].author,
               books[i].price,
               books[i].pages);
    }
    printf("\n");
}

// Function to find book by ID
struct Book* searchByID(struct Book books[], int count, int id) {
    for(int i = 0; i < count; i++) {
        if(books[i].bookID == id) {
            return &books[i];
        }
    }
    return NULL;
}

// Function to find most expensive book
struct Book* findMostExpensive(struct Book books[], int count) {
    struct Book *expensive = &books[0];
    for(int i = 1; i < count; i++) {
        if(books[i].price > expensive->price) {
            expensive = &books[i];
        }
    }
    return expensive;
}

// Function to calculate total value of inventory
float totalInventoryValue(struct Book books[], int count) {
    float total = 0;
    for(int i = 0; i < count; i++) {
        total += books[i].price;
    }
    return total;
}

// Function to find books within price range
void filterByPrice(struct Book books[], int count, float min, float max) {
    printf("Books between $%.2f and $%.2f:\n\n", min, max);
    int found = 0;
    
    for(int i = 0; i < count; i++) {
        if(books[i].price >= min && books[i].price <= max) {
            printf("ID: %d, Title: %s, Price: $%.2f\n",
                   books[i].bookID,
                   books[i].title,
                   books[i].price);
            found++;
        }
    }
    
    if(found == 0) {
        printf("No books found in this price range.\n");
    }
    printf("\n");
}

int main() {
    printf("===== ARRAY OF STRUCTURES =====\n");

    // Array of structures with initialization
    struct Book library[] = {
        {1001, "C Programming Language", "Kernighan & Ritchie", 45.99, 274},
        {1002, "The C++ Programming Language", "Bjarne Stroustrup", 89.99, 1366},
        {1003, "Data Structures using C", "Lipschutz", 35.50, 500},
        {1004, "Linux Programming", "Michael Kerrisk", 59.99, 1506},
        {1005, "Introduction to Algorithms", "Cormen et al.", 99.99, 1312},
        {1006, "Operating System Concepts", "Silberschatz", 75.50, 1000}
    };

    int totalBooks = sizeof(library) / sizeof(library[0]);

    // Display all books
    displayAllBooks(library, totalBooks);

    // Search for a specific book
    printf("===== SEARCH EXAMPLE =====\n");
    int searchID = 1003;
    struct Book *found = searchByID(library, totalBooks, searchID);
    if(found != NULL) {
        printf("Found Book:\n");
        printf("ID: %d\nTitle: %s\nAuthor: %s\nPrice: $%.2f\nPages: %d\n\n",
               found->bookID, found->title, found->author, found->price, found->pages);
    } else {
        printf("Book with ID %d not found.\n\n", searchID);
    }

    // Find most expensive book
    printf("===== MOST EXPENSIVE BOOK =====\n");
    struct Book *expensive = findMostExpensive(library, totalBooks);
    printf("Title: %s\nPrice: $%.2f\n\n",
           expensive->title, expensive->price);

    // Filter by price range
    printf("===== FILTER BY PRICE =====\n");
    filterByPrice(library, totalBooks, 40.0, 80.0);

    // Calculate total inventory value
    printf("===== INVENTORY VALUE =====\n");
    float totalValue = totalInventoryValue(library, totalBooks);
    printf("Total Books: %d\n", totalBooks);
    printf("Total Inventory Value: $%.2f\n\n", totalValue);

    // Memory information
    printf("===== MEMORY INFORMATION =====\n");
    printf("Size of one Book structure: %lu bytes\n", sizeof(struct Book));
    printf("Number of books in array: %d\n", totalBooks);
    printf("Total array size: %lu bytes\n", sizeof(library));

    // Modifying array elements
    printf("\n===== MODIFYING ARRAY ELEMENTS =====\n");
    printf("Original price of Book ID 1001: $%.2f\n", library[0].price);
    library[0].price = 39.99;  // Apply discount
    printf("New price after discount: $%.2f\n", library[0].price);

    return 0;
}
