
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "contact.h"
 
/* Reads a menu choice as a whole line and consumes the trailing newline.
   Using scanf("%d", ...) here would leave "\n" sitting in stdin, which
   the fgets() calls in contact.c would then read as a blank line for
   the next prompt -- that mismatch was the original bug in this file. */
static int readChoice(void)
{
    char line[32];
    if (fgets(line, sizeof(line), stdin) == NULL) {
        return -1; /* treat EOF as an exit-triggering invalid choice */
    }
    return atoi(line);
}
 
int main() {
    int choice;
    AddressBook addressBook;
    initialize(&addressBook); // Initialize the address book
 
    do {
        printf("\nAddress Book Menu:\n");
        printf("1. Create contact\n");
        printf("2. Search contact\n");
        printf("3. Edit contact\n");
        printf("4. Delete contact\n");
        printf("5. List all contacts\n");
        printf("6. Exit\n");
        printf("Enter your choice: ");
        choice = readChoice();
 
        switch (choice) {
            case 1:
                createContact(&addressBook);
                break;
            case 2:
                searchContact(&addressBook);
                break;
            case 3:
                editContact(&addressBook);
                break;
            case 4:
                deleteContact(&addressBook);
                break;
            case 5: {
                printf("Select sort criteria:\n");
                printf("1. Sort by name\n");
                printf("2. Sort by phone\n");
                printf("3. Sort by email\n");
                printf("Enter your choice: ");
                int sortChoice = readChoice();
                listContacts(&addressBook, sortChoice);
                break;
            }
            case 6:
                printf("Saving and Exiting...\n");
                saveAndExit(&addressBook);
                break;
            default:
                printf("Invalid choice. Please try again.\n");
        }
    } while (choice != 6);
 
    return 0;
}
