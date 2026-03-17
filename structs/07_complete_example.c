/*
 * Program: Complete Structure and Union Management System
 * Description: Comprehensive example demonstrating all structure concepts
 * Compile: gcc 07_complete_example.c -o 07_complete_example
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define structures for a library management system
struct Date {
    int day;
    int month;
    int year;
};

struct Book {
    int bookID;
    char title[100];
    char author[50];
    struct Date publishDate;
    float price;
    int quantityAvailable;
};

// Union for alternative data representations
union BookRating {
    float stars;          // 0.0 to 5.0
    int percentage;       // 0 to 100
    char feedback[100];   // Text feedback
};

int main() {
    printf("***** LIBRARY MANAGEMENT SYSTEM *****\n");
    printf("Comprehensive Structures and Unions Example\n\n");

    // Create array of books
    struct Book library[] = {
        {1001, "C Programming Language", "Kernighan & Ritchie", 
         {22, 4, 1988}, 45.99, 5},
        
        {1002, "The C++ Programming Language", "Bjarne Stroustrup", 
         {15, 5, 2013}, 89.99, 3},
        
        {1003, "Linux Programming", "Michael Kerrisk", 
         {4, 10, 2010}, 59.99, 7},
        
        {1004, "Data Structures using C", "Lipschutz", 
         {1, 1, 2018}, 35.50, 10},
        
        {1005, "Operating Systems", "Silberschatz", 
         {5, 8, 2018}, 75.50, 4}
    };

    int totalBooks = sizeof(library) / sizeof(library[0]);

    // Display all books
    printf("===== ALL BOOKS IN LIBRARY =====\n\n");
    printf("%-7s %-35s %-20s %-15s %-12s\n",
           "ID", "Title", "Author", "Price", "Quantity");
    printf("--------------------------------------------------------------------------------\n");

    for(int i = 0; i < totalBooks; i++) {
        printf("%-7d %-35s %-20s $%-14.2f %-12d\n",
               library[i].bookID,
               library[i].title,
               library[i].author,
               library[i].price,
               library[i].quantityAvailable);
    }
    printf("\n");

    // Display nested structure information
    printf("===== BOOK DETAILS WITH PUBLICATION DATE =====\n\n");
    for(int i = 0; i < totalBooks; i++) {
        printf("Book ID: %d\n", library[i].bookID);
        printf("Title: %s\n", library[i].title);
        printf("Author: %s\n", library[i].author);
        printf("Published: %d/%d/%d\n", 
               library[i].publishDate.day,
               library[i].publishDate.month,
               library[i].publishDate.year);
        printf("Price: $%.2f\n", library[i].price);
        printf("Available: %d copies\n\n", library[i].quantityAvailable);
    }

    // Demonstrate union with ratings
    printf("===== BOOK RATINGS (USING UNIONS) =====\n\n");

    union BookRating rating1, rating2, rating3;

    // Book 1: Rating with stars
    rating1.stars = 4.8;
    printf("Book 1 - C Programming Language\n");
    printf("Rating: %.1f stars\n\n", rating1.stars);

    // Book 2: Rating with percentage
    rating2.percentage = 92;
    printf("Book 2 - The C++ Programming Language\n");
    printf("Rating: %d%%\n", rating2.percentage);
    printf("(Union shares memory, so stars value is corrupted now)\n");
    printf("If we had accessed stars: %f (unreliable)\n\n", rating2.stars);

    // Book 3: Rating with feedback (reset first)
    strcpy(rating3.feedback, "Excellent resource for learning Linux");
    printf("Book 3 - Linux Programming\n");
    printf("Feedback: %s\n\n", rating3.feedback);

    // Demonstrate pass by reference
    printf("===== OPERATIONS ON STRUCTURES =====\n\n");

    printf("Example: Increase price of first book by 10%%\n");
    float discount = library[0].price * 0.10;
    library[0].price -= discount;
    printf("Original was $45.99, Now: $%.2f\n\n", library[0].price);

    // Dynamic allocation example
    printf("===== DYNAMIC ALLOCATION EXAMPLE =====\n\n");

    struct Book *newBook = (struct Book *)malloc(sizeof(struct Book));
    
    if(newBook == NULL) {
        printf("Memory allocation failed!\n");
        return 1;
    }

    newBook->bookID = 1006;
    strcpy(newBook->title, "Advanced C Programming");
    strcpy(newBook->author, "Expert Author");
    newBook->publishDate.day = 15;
    newBook->publishDate.month = 3;
    newBook->publishDate.year = 2024;
    newBook->price = 65.00;
    newBook->quantityAvailable = 8;

    printf("Newly allocated book:\n");
    printf("ID: %d\nTitle: %s\nAuthor: %s\n",
           newBook->bookID, newBook->title, newBook->author);
    printf("Published: %d/%d/%d\n",
           newBook->publishDate.day,
           newBook->publishDate.month,
           newBook->publishDate.year);
    printf("Price: $%.2f\nQuantity: %d\n\n", 
           newBook->price, newBook->quantityAvailable);

    free(newBook);

    // Summary
    printf("===== LIBRARY STATISTICS =====\n\n");
    
    float totalValue = 0;
    int totalUnits = 0;

    for(int i = 0; i < totalBooks; i++) {
        totalValue += library[i].price * library[i].quantityAvailable;
        totalUnits += library[i].quantityAvailable;
    }

    float averagePrice = 0;
    for(int i = 0; i < totalBooks; i++) {
        averagePrice += library[i].price;
    }
    averagePrice /= totalBooks;

    printf("Total Books (Titles): %d\n", totalBooks);
    printf("Total Units Available: %d\n", totalUnits);
    printf("Total Inventory Value: $%.2f\n", totalValue);
    printf("Average Price per Book: $%.2f\n\n", averagePrice);

    // Memory information
    printf("===== MEMORY ANALYSIS =====\n\n");
    printf("Size of struct Book: %lu bytes\n", sizeof(struct Book));
    printf("Size of struct Date: %lu bytes\n", sizeof(struct Date));
    printf("Size of union BookRating: %lu bytes\n", sizeof(union BookRating));
    printf("Total library array size: %lu bytes\n\n", sizeof(library));

    printf("Memory breakdown of struct Book:\n");
    printf("  int bookID: %lu bytes\n", sizeof(int));
    printf("  char[100] title: 100 bytes\n");
    printf("  char[50] author: 50 bytes\n");
    printf("  struct Date: %lu bytes\n", sizeof(struct Date));
    printf("  float price: %lu bytes\n", sizeof(float));
    printf("  int quantityAvailable: %lu bytes\n", sizeof(int));

    return 0;
}
