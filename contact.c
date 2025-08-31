#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define FILE_NAME "contacts.txt"

struct Contact {
    char name[50];
    char phone[20];
    char email[50];
    char address[100];
};

struct Contact contact;

// Function prototypes
void addContact();
void viewContacts();
void searchContact();
void updateContact();
void deleteContact();
void menu();

int main() {
    menu();
    return 0;
}

// Display menu
void menu() {
    int choice;
    while (1) {
        printf("\n=== Contact Management System ===\n");
        printf("1. Add Contact\n");
        printf("2. View All Contacts\n");
        printf("3. Search Contact\n");
        printf("4. Update Contact\n");
        printf("5. Delete Contact\n");
        printf("6. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        getchar(); // clear buffer

        switch (choice) {
            case 1: addContact(); break;
            case 2: viewContacts(); break;
            case 3: searchContact(); break;
            case 4: updateContact(); break;
            case 5: deleteContact(); break;
            case 6: printf("Exiting program...\n"); exit(0);
            default: printf("Invalid choice! Try again.\n");
        }
    }
}

// Add new contact
void addContact() {
    FILE *fp = fopen(FILE_NAME, "a");
    if (fp == NULL) {
        printf("Error opening file!\n");
        return;
    }

    printf("Enter Name: ");
    fgets(contact.name, 50, stdin);
    contact.name[strcspn(contact.name, "\n")] = 0;

    printf("Enter Phone: ");
    fgets(contact.phone, 20, stdin);
    contact.phone[strcspn(contact.phone, "\n")] = 0;

    printf("Enter Email: ");
    fgets(contact.email, 50, stdin);
    contact.email[strcspn(contact.email, "\n")] = 0;

    printf("Enter Address: ");
    fgets(contact.address, 100, stdin);
    contact.address[strcspn(contact.address, "\n")] = 0;

    fwrite(&contact, sizeof(contact), 1, fp);
    fclose(fp);

    printf("✅ Contact Added Successfully!\n");
}

// View all contacts
void viewContacts() {
    FILE *fp = fopen(FILE_NAME, "r");
    if (fp == NULL) {
        printf("No contacts found.\n");
        return;
    }
    printf("\n--- Contact List ---\n");
    while (fread(&contact, sizeof(contact), 1, fp)) {
        printf("Name: %s\nPhone: %s\nEmail: %s\nAddress: %s\n\n",
               contact.name, contact.phone, contact.email, contact.address);
    }
    fclose(fp);
}

// Search contact by name
void searchContact() {
    char searchName[50];
    int found = 0;
    FILE *fp = fopen(FILE_NAME, "r");
    if (fp == NULL) {
        printf("No contacts available.\n");
        return;
    }
    printf("Enter name to search: ");
    fgets(searchName, 50, stdin);
    searchName[strcspn(searchName, "\n")] = 0;

    while (fread(&contact, sizeof(contact), 1, fp)) {
        if (strcmp(contact.name, searchName) == 0) {
            printf("\nContact Found:\n");
            printf("Name: %s\nPhone: %s\nEmail: %s\nAddress: %s\n",
                   contact.name, contact.phone, contact.email, contact.address);
            found = 1;
            break;
        }
    }
    if (!found) printf("❌ Contact not found!\n");
    fclose(fp);
}

// Update contact
void updateContact() {
    char searchName[50];
    int found = 0;
    FILE *fp = fopen(FILE_NAME, "r+");
    if (fp == NULL) {
        printf("No contacts available.\n");
        return;
    }
    printf("Enter name to update: ");
    fgets(searchName, 50, stdin);
    searchName[strcspn(searchName, "\n")] = 0;

    while (fread(&contact, sizeof(contact), 1, fp)) {
        if (strcmp(contact.name, searchName) == 0) {
            printf("\nEnter New Phone: ");
            fgets(contact.phone, 20, stdin);
            contact.phone[strcspn(contact.phone, "\n")] = 0;

            printf("Enter New Email: ");
            fgets(contact.email, 50, stdin);
            contact.email[strcspn(contact.email, "\n")] = 0;

            printf("Enter New Address: ");
            fgets(contact.address, 100, stdin);
            contact.address[strcspn(contact.address, "\n")] = 0;

            fseek(fp, -sizeof(contact), SEEK_CUR);
            fwrite(&contact, sizeof(contact), 1, fp);
            printf("✅ Contact Updated Successfully!\n");
            found = 1;
            break;
        }
    }
    if (!found) printf("❌ Contact not found!\n");
    fclose(fp);
}

// Delete contact
void deleteContact() {
    char searchName[50];
    int found = 0;
    FILE *fp = fopen(FILE_NAME, "r");
    FILE *temp = fopen("temp.txt", "w");

    if (fp == NULL || temp == NULL) {
        printf("Error opening file!\n");
        return;
    }

    printf("Enter name to delete: ");
    fgets(searchName, 50, stdin);
    searchName[strcspn(searchName, "\n")] = 0;

    while (fread(&contact, sizeof(contact), 1, fp)) {
        if (strcmp(contact.name, searchName) != 0) {
            fwrite(&contact, sizeof(contact), 1, temp);
        } else {
            found = 1;
        }
    }
    fclose(fp);
    fclose(temp);

    remove(FILE_NAME);
    rename("temp.txt", FILE_NAME);

    if (found)
        printf("✅ Contact Deleted Successfully!\n");
    else
        printf("❌ Contact not found!\n");
}