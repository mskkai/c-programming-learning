/*
 * Program: Random File Access (fseek, ftell, rewind)
 * Description: Demonstrates random access to files using seek operations
 * Compile: gcc 04_random_access.c -o 04_random_access
 * Run: ./04_random_access
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Record {
    int id;
    char name[30];
    float balance;
};

int main() {
    printf("===== RANDOM FILE ACCESS =====\n\n");

    // ============ CREATING BINARY FILE ============
    printf("Step 1: CREATING BINARY DATABASE FILE\n");
    printf("------------------------------------\n");

    FILE *file = fopen("accounts.bin", "wb");

    if(file == NULL) {
        printf("Error: Could not create file!\n");
        return 1;
    }

    printf("Creating database with 10 account records...\n");

    struct Record records[] = {
        {1001, "Alice Johnson", 5000.50},
        {1002, "Bob Smith", 3500.75},
        {1003, "Charlie Brown", 7200.00},
        {1004, "Diana Prince", 4800.25},
        {1005, "Eve Wilson", 6100.00},
        {1006, "Frank Miller", 2900.50},
        {1007, "Grace Lee", 8500.00},
        {1008, "Henry Davis", 3300.75},
        {1009, "Iris Chen", 5600.00},
        {1010, "Jack Wilson", 4200.50}
    };

    int numRecords = sizeof(records) / sizeof(records[0]);

    for(int i = 0; i < numRecords; i++) {
        fwrite(&records[i], sizeof(struct Record), 1, file);
    }

    printf("Created %d records\n\n", numRecords);
    fclose(file);

    // ============ USING SEEK_SET ============
    printf("Step 2: SEEKING TO SPECIFIC POSITIONS (SEEK_SET)\n");
    printf("----------------------------------------------\n");

    file = fopen("accounts.bin", "rb");

    if(file == NULL) {
        printf("Error: Could not open file!\n");
        return 1;
    }

    printf("Reading 3rd record (index 2):\n");

    // Seek to 3rd record (0-based indexing: 2 * sizeof)
    fseek(file, 2 * sizeof(struct Record), SEEK_SET);

    struct Record record;
    fread(&record, sizeof(struct Record), 1, file);

    printf("ID: %d, Name: %s, Balance: $%.2f\n\n",
           record.id, record.name, record.balance);

    printf("Reading 7th record (index 6):\n");

    fseek(file, 6 * sizeof(struct Record), SEEK_SET);
    fread(&record, sizeof(struct Record), 1, file);

    printf("ID: %d, Name: %s, Balance: $%.2f\n\n",
           record.id, record.name, record.balance);

    fclose(file);

    // ============ USING SEEK_END ============
    printf("Step 3: SEEKING FROM END (SEEK_END)\n");
    printf("---------------------------------\n");

    file = fopen("accounts.bin", "rb");

    if(file == NULL) {
        printf("Error: Could not open file!\n");
        return 1;
    }

    printf("Reading LAST record:\n");

    // Seek to 1 record before end
    fseek(file, -1 * (long)sizeof(struct Record), SEEK_END);

    fread(&record, sizeof(struct Record), 1, file);

    printf("ID: %d, Name: %s, Balance: $%.2f\n\n",
           record.id, record.name, record.balance);

    printf("Reading 3rd from last record:\n");

    // Seek to 3 records before end
    fseek(file, -3 * (long)sizeof(struct Record), SEEK_END);

    fread(&record, sizeof(struct Record), 1, file);

    printf("ID: %d, Name: %s, Balance: $%.2f\n\n",
           record.id, record.name, record.balance);

    fclose(file);

    // ============ USING FTELL ============
    printf("Step 4: GETTING CURRENT POSITION (FTELL)\n");
    printf("--------------------------------------\n");

    file = fopen("accounts.bin", "rb");

    if(file == NULL) {
        printf("Error: Could not open file!\n");
        return 1;
    }

    printf("File position tracking:\n");

    // Initial position
    printf("Initial position: %ld bytes\n", ftell(file));

    // Read first record
    fread(&record, sizeof(struct Record), 1, file);
    printf("After reading 1st record: %ld bytes\n", ftell(file));

    // Read second record
    fread(&record, sizeof(struct Record), 1, file);
    printf("After reading 2nd record: %ld bytes\n", ftell(file));

    // Seek to position 0
    fseek(file, 0, SEEK_SET);
    printf("After seeking to 0: %ld bytes\n\n", ftell(file));

    fclose(file);

    // ============ CALCULATING FILE STATISTICS ============
    printf("Step 5: FILE SIZE AND RECORD COUNT\n");
    printf("----------------------------------\n");

    file = fopen("accounts.bin", "rb");

    if(file == NULL) {
        printf("Error: Could not open file!\n");
        return 1;
    }

    // Seek to end and get position
    fseek(file, 0, SEEK_END);
    long fileSize = ftell(file);

    printf("File size: %ld bytes\n", fileSize);
    printf("Size per record: %lu bytes\n", sizeof(struct Record));
    printf("Number of records: %ld\n\n", fileSize / sizeof(struct Record));

    fclose(file);

    // ============ USING REWIND ============
    printf("Step 6: USING REWIND\n");
    printf("-------------------\n");

    file = fopen("accounts.bin", "rb");

    if(file == NULL) {
        printf("Error: Could not open file!\n");
        return 1;
    }

    printf("Reading first record:\n");

    fread(&record, sizeof(struct Record), 1, file);
    printf("ID: %d, Name: %s, Balance: $%.2f\n", record.id, record.name, record.balance);

    printf("Position after read: %ld\n", ftell(file));

    // Rewind to beginning
    rewind(file);
    printf("Position after rewind: %ld\n", ftell(file));

    printf("\nReading first record again (after rewind):\n");

    fread(&record, sizeof(struct Record), 1, file);
    printf("ID: %d, Name: %s, Balance: $%.2f\n\n", record.id, record.name, record.balance);

    fclose(file);

    // ============ SEQUENTIAL SEEKING ============
    printf("Step 7: SEEKING SEQUENTIALLY THROUGH FILE\n");
    printf("---------------------------------------\n");

    file = fopen("accounts.bin", "rb");

    if(file == NULL) {
        printf("Error: Could not open file!\n");
        return 1;
    }

    printf("All records with their positions:\n");
    printf("Position | ID    | Name           | Balance\n");
    printf("--------------------------------------------------\n");

    for(int i = 0; i < numRecords; i++) {
        fseek(file, i * sizeof(struct Record), SEEK_SET);

        long pos = ftell(file);
        fread(&record, sizeof(struct Record), 1, file);

        printf("%-8ld | %5d | %-14s | $%.2f\n",
               pos, record.id, record.name, record.balance);
    }

    printf("\n");

    fclose(file);

    // ============ SEEKING WITH OFFSET FROM CURRENT ============
    printf("Step 8: SEEKING RELATIVE TO CURRENT POSITION\n");
    printf("-------------------------------------------\n");

    file = fopen("accounts.bin", "rb");

    if(file == NULL) {
        printf("Error: Could not open file!\n");
        return 1;
    }

    // Read first record
    fread(&record, sizeof(struct Record), 1, file);
    printf("Current record: %s (Position: %ld)\n\n", record.name, ftell(file));

    // Skip next record and read the one after
    printf("Skipping 1 record and reading next:\n");
    fseek(file, sizeof(struct Record), SEEK_CUR);  // Skip 1 record
    fread(&record, sizeof(struct Record), 1, file);
    printf("Skipped record, now at: %s (Position: %ld)\n\n", record.name, ftell(file));

    // Move back 2 records
    printf("Moving back 2 records:\n");
    fseek(file, -2 * (long)sizeof(struct Record), SEEK_CUR);
    long pos = ftell(file);
    fread(&record, sizeof(struct Record), 1, file);
    printf("Now at: %s (Position before read: %ld)\n\n", record.name, pos);

    fclose(file);

    // ============ SEARCHING WITH RANDOM ACCESS ============
    printf("Step 9: BINARY SEARCH CAPABILITY\n");
    printf("-------------------------------\n");

    file = fopen("accounts.bin", "rb");

    if(file == NULL) {
        printf("Error: Could not open file!\n");
        return 1;
    }

    int searchID = 1007;
    int found = 0;

    printf("Searching for account ID: %d\n\n", searchID);

    for(int i = 0; i < numRecords; i++) {
        fseek(file, i * sizeof(struct Record), SEEK_SET);
        fread(&record, sizeof(struct Record), 1, file);

        if(record.id == searchID) {
            printf("Found!\n");
            printf("ID: %d\n", record.id);
            printf("Name: %s\n", record.name);
            printf("Balance: $%.2f\n", record.balance);
            printf("Position in file: %ld\n\n", i * sizeof(struct Record));
            found = 1;
            break;
        }
    }

    if(!found) {
        printf("Account not found!\n\n");
    }

    fclose(file);

    printf("===== RANDOM ACCESS ADVANTAGES =====\n");
    printf("- Direct access to any record\n");
    printf("- No need to read from beginning\n");
    printf("- Efficient for databases\n");
    printf("- Quick updates and modifications\n");
    printf("- Better for large files\n\n");

    printf("===== END OF DEMONSTRATION =====\n");
    printf("File created: accounts.bin\n");

    return 0;
}
