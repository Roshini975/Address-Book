#include <stdio.h>
#include <string.h>
#include "file.h"
 
#define CONTACTS_FILENAME "contacts.txt"
 
/* Plain-text format, one field per line, contacts separated by blank
   line handling is avoided by writing a record count up front:
 
       <contactCount>
       name
       phone
       email
       name
       phone
       email
       ...
*/
 
void saveContactsToFile(AddressBook *addressBook)
{
    FILE *fp = fopen(CONTACTS_FILENAME, "w");
    if (fp == NULL) {
        printf("Error: could not open %s for writing.\n", CONTACTS_FILENAME);
        return;
    }
 
    fprintf(fp, "%d\n", addressBook->contactCount);
    for (int i = 0; i < addressBook->contactCount; ++i) {
        fprintf(fp, "%s\n", addressBook->contacts[i].name);
        fprintf(fp, "%s\n", addressBook->contacts[i].phone);
        fprintf(fp, "%s\n", addressBook->contacts[i].email);
    }
 
    fclose(fp);
    printf("Saved %d contact(s) to %s.\n", addressBook->contactCount, CONTACTS_FILENAME);
}
 
void loadContactsFromFile(AddressBook *addressBook)
{
    FILE *fp = fopen(CONTACTS_FILENAME, "r");
    if (fp == NULL) {
        /* Not an error on first run: file simply doesn't exist yet. */
        return;
    }
 
    int count = 0;
    if (fscanf(fp, "%d\n", &count) != 1) {
        fclose(fp);
        return;
    }
 
    for (int i = 0; i < count && addressBook->contactCount < MAX_CONTACTS; ++i) {
        Contact c;
        if (fgets(c.name, sizeof(c.name), fp) == NULL) break;
        c.name[strcspn(c.name, "\n")] = '\0';
 
        if (fgets(c.phone, sizeof(c.phone), fp) == NULL) break;
        c.phone[strcspn(c.phone, "\n")] = '\0';
 
        if (fgets(c.email, sizeof(c.email), fp) == NULL) break;
        c.email[strcspn(c.email, "\n")] = '\0';
 
        addressBook->contacts[addressBook->contactCount++] = c;
    }
 
    fclose(fp);
}
 