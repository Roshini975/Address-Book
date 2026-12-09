#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "contact.h"
#include "file.h"
#include "populate.h"
 
/* Reads a line of input safely and strips the trailing newline.
   Using fgets instead of scanf("%s", ...) because names can contain
   spaces and scanf gives no protection against buffer overflow. */
static void readLine(char *buffer, int size)
{
    if (fgets(buffer, size, stdin) != NULL) {
        size_t len = strlen(buffer);
        if (len > 0 && buffer[len - 1] == '\n') {
            buffer[len - 1] = '\0';
        } else {
            /* input longer than buffer: flush the rest of the line */
            int c;
            while ((c = getchar()) != '\n' && c != EOF) { }
        }
    }
}
 
/* Comparator functions for qsort, one per sort criteria */
static int compareByName(const void *a, const void *b)
{
    return strcmp(((const Contact *)a)->name, ((const Contact *)b)->name);
}
 
static int compareByPhone(const void *a, const void *b)
{
    return strcmp(((const Contact *)a)->phone, ((const Contact *)b)->phone);
}
 
static int compareByEmail(const void *a, const void *b)
{
    return strcmp(((const Contact *)a)->email, ((const Contact *)b)->email);
}
 
void listContacts(AddressBook *addressBook, int sortCriteria)
{
    if (addressBook->contactCount == 0) {
        printf("No contacts to display.\n");
        return;
    }
 
    /* Sort a temporary copy so the underlying storage order (and any
       indices callers may be relying on) is not disturbed by a print. */
    Contact sorted[MAX_CONTACTS];
    memcpy(sorted, addressBook->contacts, sizeof(Contact) * addressBook->contactCount);
 
    switch (sortCriteria) {
        case 1:
            qsort(sorted, addressBook->contactCount, sizeof(Contact), compareByName);
            break;
        case 2:
            qsort(sorted, addressBook->contactCount, sizeof(Contact), compareByPhone);
            break;
        case 3:
            qsort(sorted, addressBook->contactCount, sizeof(Contact), compareByEmail);
            break;
        default:
            printf("Invalid sort criteria. Showing unsorted list.\n");
            break;
    }
 
    printf("\n%-25s %-15s %-30s\n", "Name", "Phone", "Email");
    printf("--------------------------------------------------------------\n");
    for (int i = 0; i < addressBook->contactCount; ++i) {
        printf("%-25s %-15s %-30s\n",
               sorted[i].name, sorted[i].phone, sorted[i].email);
    }
}
 
void initialize(AddressBook *addressBook) {
    addressBook->contactCount = 0;
    populateAddressBook(addressBook);
 
    // Load contacts from file during initialization (After files)
    //loadContactsFromFile(addressBook);
}
 
void saveAndExit(AddressBook *addressBook) {
    saveContactsToFile(addressBook); // Save contacts to file
    exit(EXIT_SUCCESS); // Exit the program
}
 
void createContact(AddressBook *addressBook)
{
    if (addressBook->contactCount >= MAX_CONTACTS) {
        printf("Address book is full. Cannot add more contacts.\n");
        return;
    }
 
    Contact newContact;
 
    printf("Enter name: ");
    readLine(newContact.name, sizeof(newContact.name));
 
    printf("Enter phone: ");
    readLine(newContact.phone, sizeof(newContact.phone));
 
    printf("Enter email: ");
    readLine(newContact.email, sizeof(newContact.email));
 
    if (strlen(newContact.name) == 0) {
        printf("Name cannot be empty. Contact not added.\n");
        return;
    }
 
    addressBook->contacts[addressBook->contactCount] = newContact;
    addressBook->contactCount++;
    printf("Contact added successfully.\n");
}
 
/* Returns the index of the first contact whose name matches (case-sensitive,
   substring match), or -1 if none is found. Shared by search/edit/delete
   so the three menu options behave consistently. */
static int findContactIndexByName(AddressBook *addressBook, const char *query)
{
    for (int i = 0; i < addressBook->contactCount; ++i) {
        if (strstr(addressBook->contacts[i].name, query) != NULL) {
            return i;
        }
    }
    return -1;
}
 
void searchContact(AddressBook *addressBook)
{
    char query[50];
    printf("Enter name to search: ");
    readLine(query, sizeof(query));
 
    int found = 0;
    for (int i = 0; i < addressBook->contactCount; ++i) {
        if (strstr(addressBook->contacts[i].name, query) != NULL) {
            printf("Name: %s | Phone: %s | Email: %s\n",
                   addressBook->contacts[i].name,
                   addressBook->contacts[i].phone,
                   addressBook->contacts[i].email);
            found = 1;
        }
    }
 
    if (!found) {
        printf("No contact found matching \"%s\".\n", query);
    }
}
 
void editContact(AddressBook *addressBook)
{
    char query[50];
    printf("Enter the name of the contact to edit: ");
    readLine(query, sizeof(query));
 
    int index = findContactIndexByName(addressBook, query);
    if (index == -1) {
        printf("No contact found matching \"%s\".\n", query);
        return;
    }
 
    Contact *c = &addressBook->contacts[index];
    printf("Editing contact: %s\n", c->name);
 
    printf("Enter new name (leave blank to keep \"%s\"): ", c->name);
    char input[50];
    readLine(input, sizeof(input));
    if (strlen(input) > 0) strcpy(c->name, input);
 
    printf("Enter new phone (leave blank to keep \"%s\"): ", c->phone);
    readLine(input, sizeof(input));
    if (strlen(input) > 0) strcpy(c->phone, input);
 
    printf("Enter new email (leave blank to keep \"%s\"): ", c->email);
    readLine(input, sizeof(input));
    if (strlen(input) > 0) strcpy(c->email, input);
 
    printf("Contact updated successfully.\n");
}
 
void deleteContact(AddressBook *addressBook)
{
    char query[50];
    printf("Enter the name of the contact to delete: ");
    readLine(query, sizeof(query));
 
    int index = findContactIndexByName(addressBook, query);
    if (index == -1) {
        printf("No contact found matching \"%s\".\n", query);
        return;
    }
 
    printf("Deleting: %s\n", addressBook->contacts[index].name);
 
    /* Shift everything after index left by one to close the gap */
    for (int i = index; i < addressBook->contactCount - 1; ++i) {
        addressBook->contacts[i] = addressBook->contacts[i + 1];
    }
    addressBook->contactCount--;
 
    printf("Contact deleted successfully.\n");
}
 