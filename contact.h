/*
-----------------------------------------------------------------------------------------------------------------------------------
Author        : Abhishek Y
Date          : 08/11/2025
File Name     : contact.h
Description   : Header file defining the core data structures and function prototypes
                for the Address Book Project.
                It includes the definitions for the Contact and AddressBook structures,
                as well as function declarations for creating, editing, deleting,
                searching, listing, initializing, and saving contact information.
-----------------------------------------------------------------------------------------------------------------------------------
*/
#ifndef CONTACT_H
#define CONTACT_H

#define MAX_CONTACTS 100

typedef struct
{
    char name[50];
    char phone[20];
    char email[50];
} Contact;

typedef struct
{
    Contact contacts[100];
    int contactCount;
} AddressBook;

void createContact(AddressBook *addressBook);
int searchContact(AddressBook *addressBook);
void editContact(AddressBook *addressBook);
void deleteContact(AddressBook *addressBook);
void listContacts(AddressBook *addressBook, int sortCriteria);
void initialize(AddressBook *addressBook);
void saveContactsToFile(AddressBook *AddressBook);

#endif
