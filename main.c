/*
===============================================================================
Author        : Abhishek Y
Date          : 08/11/2025
File Name     : main.c
Description   : Implementation of the Address Book Project.
                This program allows users to create, view, edit, search, 
                and delete contact information such as name, phone number, 
                and email address. The data is managed dynamically and can 
                be stored or retrieved efficiently.

Sample Execution:
-------------------------------------------------------------------------------
Test Case 1:
user@Abhishek Y] ./address_book
1. Create contact
2. Search contact
3. Edit contact
4. Delete contact
5. List all contacts
6. Save contacts
Enter your choice : 1

Enter Name        : Johnny Doe
Enter Phone Number: 9874561232
Enter Email ID    : johnny.doe@gmail.com

Contact added successfully!

-------------------------------------------------------------------------------
Test Case 2:
user@Abhishek Y] ./address_book
Enter your choice : 5

--- Contact List ---
1   Johnny Doe  9874561232  johnny.doe@example.com
-------------------------------------------------------------------------------

Output:
Displays, edits, or manages contact details based on user input.
===============================================================================
*/

#include <stdio.h>
#include "contact.h"

int main()
{
    int choice;
    int sortChoice;
    AddressBook addressBook;
    initialize(&addressBook); // Initialize the address book

    do
    {
        printf("\nAddress Book Menu:\n");
        printf("1. Create contact\n");
        printf("2. Search contact\n");
        printf("3. Edit contact\n");
        printf("4. Delete contact\n");
        printf("5. List all contacts\n");
        printf("6. Save contacts\n");
        printf("7. Exit\n");
        printf("\nEnter your choice: ");
        scanf("%d", &choice);

        switch (choice)
        {
        case 1:
            createContact(&addressBook);
            break;
        case 2:
            searchContact(&addressBook);
            break;
        case 3:
            editContact(&addressBook);
            break;

            //-----Delete contact----
        case 4:
            deleteContact(&addressBook);
            break;

            //-----Listing contacts-----
        case 5:
            do
            {
                printf("\n");
                printf("Enter Your Choice To Sort By: \n");
                printf("1.Sort By Name\n");
                printf("2.Sort By Phone\n");
                printf("3.Sort By Email\n");
                printf("4.Default list without sorting\n");
                printf("\nEnter Your Choice: ");
                scanf("%d", &sortChoice);

            } while (sortChoice < 1 || sortChoice > 4);
            listContacts(&addressBook, sortChoice);
            break;

        case 6:
            printf("Saving and Exiting...\n");
            saveContactsToFile(&addressBook);
            break;

        case 7:
            printf("#####-----Exited Successfully-----#####\n");
            break;

        default:
            printf("Invalid choice. Please try again.\n");
        }
    } while (choice != 7);

    return 0;
}
