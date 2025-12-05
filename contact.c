/*
-----------------------------------------------------------------------------------------------------------------------------------
Author        : Abhishek Y
Date          : 08/11/2025
File Name     : contact.c
Description   : Implementation of the Address Book Project.
                This program allows users to create, view, edit, search,
                and delete contact information such as name, phone number,
                and email address. The data is managed dynamically and can
                be stored or retrieved efficiently.
-------------------------------------------------------------------------------------------------------------------------------------
*/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "contact.h"
#include "file.h"
#include "populate.h"

void listContacts(AddressBook *addressBook, int sortCriteria)
{
    // Sort contacts based on the chosen criteria
    int n = addressBook->contactCount;
    Contact temp; // User defined data type in structure.

    if (sortCriteria == 4)
    {
        printf("Displaying Default Contacts list\n");
    }

    else
    {
        for (int i = 0; i < n - 1; i++)
            for (int j = i + 1; j < n; j++)
            {
                {
                    int compare = 0;

                    if (sortCriteria == 1) // Sort by Name.
                    {
                        compare = strcmp(addressBook->contacts[i].name, addressBook->contacts[j].name);
                    }

                    else if (sortCriteria == 2) // sort by Phone.
                    {
                        compare = strcmp(addressBook->contacts[i].phone, addressBook->contacts[j].phone);
                    }

                    else if (sortCriteria == 3) // sort by Email.
                    {
                        compare = strcmp(addressBook->contacts[i].email, addressBook->contacts[j].email);
                    }

                    if (compare > 0)
                    {
                        // Swap Contacts (Contact temp is used here as a user defined Data type)
                        temp = addressBook->contacts[i];
                        addressBook->contacts[i] = addressBook->contacts[j];
                        addressBook->contacts[j] = temp;
                    }
                }
            }
        printf("###--Contacts Sorted Succesfully--###\n");
    }

    // Listing a contacts
    printf("\n---------------------------------------------------------------");
    printf("\n%-10s %-15s %-15s %-25s\n", "S.No", "Name", "Phone", "Email");
    printf("---------------------------------------------------------------\n");

    for (int i = 0; i < addressBook->contactCount; i++)
    {
        printf("%d\t %s\t %s\t %s\n", i + 1, addressBook->contacts[i].name, addressBook->contacts[i].phone, addressBook->contacts[i].email);
    }
    printf("---------------------------------------------------------------\n");
}

void initialize(AddressBook *addressBook)
{
    addressBook->contactCount = 0;
    // populateAddressBook(addressBook);

    // Load contacts from file during initialization (After files)
    loadContactsFromFile(addressBook);
}

void saveAndExit(AddressBook *addressBook)
{
    saveContactsToFile(addressBook); // Save contacts to file
    exit(EXIT_SUCCESS);              // Exit the program
}

// Function declaration for validation of name/phone/email.
int createname(char *name);
int createphone(char *phone);
int createemail(char *email);
void createContact(AddressBook *addressBook)
{
    /* Define the logic to create a Contacts */
    char Name[50];
    char Phone[50];
    char Email[50];

    // Taking Name from the User
    int n, p, e;
    do
    {
        printf("Enter your name: ");
        scanf(" %[^\n]", Name);

        n = createname(Name); // function call for Name

        if (n == 0)
        {
            printf("Error! : Invalid Name\n");
        }
    } while (n == 0);

    strcpy(addressBook->contacts[addressBook->contactCount].name, Name);

    // Taking Phone number from the user and validation
    do
    {
        printf("Enter Phone Number: ");
        scanf(" %[^\n]", Phone);

        p = createphone(Phone); // function call for phone number

        int i = 0, f = 0;
        for (int i = 0; i < addressBook->contactCount; i++)
        {
            if (strcmp(addressBook->contacts[i].phone, Phone) == 0)
            {
                printf("Error! : Contact Already Exist\n");
                p = 0;
                break; // stop checking further — no need
            }
        }

    } while (p == 0);

    strcpy(addressBook->contacts[addressBook->contactCount].phone, Phone);

    // Taking Email from the user
    do
    {
        printf("Enter E-mail address: ");
        scanf(" %[^\n]", Email);

        e = createemail(Email); // function call for Email

        int i = 0, f = 0;
        while (i < addressBook->contactCount)
        {
            f = strcmp(addressBook->contacts[i].email, Email);

            if (f == 0)
            {
                printf("Email ALready exist\n");
                e = 0;
                break; // Stop checking further no need
            }
            i++;
        }
        if (e == 0)
        {
            printf("Error! : Invalid email\n");
        }
    } while (e == 0);

    strcpy(addressBook->contacts[addressBook->contactCount].email, Email);

    addressBook->contactCount++;
    printf("Contact Created Succesfully\n");
}

// Name validation
int createname(char *name)
{
    int i = 0;
    while (name[i])
    {
        if (name[0] == ' ' || name[0] == '.')
            return 0;

        if (!(name[i] >= 'A' && name[i] <= 'Z' || name[i] >= 'a' && name[i] <= 'z' || name[i] == ' '))
        {
            return 0;
        }

        if (name[i] == ' ' && name[i + 1] == ' ')
        {
            return 0;
        }
        i++;
    }
    return 1;
}

// Phone Number Validation
int createphone(char *phone)
{
    int i = 0, len;
    len = strlen(phone);

    while (phone[i])
    {
        if (!(phone[i] >= '0' && phone[i] <= '9'))
        {
            printf("Error! : All Elements should be numbers\n");
            return 0;
        }
        i++;
    }

    if (phone[0] == '0' || phone[0] == '1')
    {
        printf("Error! : Invalid starting digit\n");
        return 0;
    }

    if (!(len == 10))
    {
        printf("Phone number must be 10 digit\n");
        return 0;
    }
    return 1;
}

// Email Validation
int createemail(char *email)
{
    int i = 0, len = strlen(email), count = 0;

    if (email[0] == '@' || email[0] == '.' || email[len - 1] == '@' || email[len - 1] == '.')
    {
        return 0;
    }
    char *p = strchr(email, '@');
    if (p == NULL)
    {
        return 0;
    }
    if (!(strstr(p, ".com") || strstr(p, ".in") || strstr(p, ".edu")))
    {
        return 0;
    }

    while (email[i])
    {
        if (!(email[i] >= 'a' && email[i] <= 'z' || email[i] == '@' || email[i] == '.' || email[i] >= '0' && email[i] <= '9'))
        {
            return 0;
        }

        if (email[i] == '@')
        {
            count++;
            if (count != 1)
            {
                return 0;
            }
        }

        if (email[i] == '@' && email[i + 1] == '@' || email[i] == '.' && email[i + 1] == '.')
        {
            return 0;
        }
        i++;
    }
    return 1;
}

int searchContact(AddressBook *addressBook)
{
    /* Define the logic for search */
    char name[50];
    char phone[20];
    char email[50];
    int count = addressBook->contactCount;

    int choice;
    do
    {
        printf("\n--------------------------\n");
        printf("Enter Search By: \n");
        printf("1).Name\n2).Phone\n3).Email\n4).Back To Menu\n");
        printf("\n--------------------------\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        if (choice == 4)
        {
            break;
        }

        int flag = 0;
        if (choice == 1)
        {
            printf("Enter Your Name: ");
            scanf(" %[^\n]", name);
            for (int i = 0; i < count; i++)
            {
                if (strcasecmp(addressBook->contacts[i].name, name) == 0) // here i am using strcasecmp for case sensitiveboth('A' & 'a')
                {
                    printf("%d\t %s\t %s\t %s\n", i + 1, addressBook->contacts[i].name, addressBook->contacts[i].phone, addressBook->contacts[i].email);
                    flag = 1;
                    continue;
                }
            }
            if (!flag)
            {
                printf("Not Found!\n");
            }
        }

        else if (choice == 2)
        {
            printf("Enter Your Phone: ");
            scanf(" %[^\n]", phone);

            for (int i = 0; i < count; i++)
            {
                if (strcmp(addressBook->contacts[i].phone, phone) == 0)
                {
                    printf("%d\t %s\t %s\t %s\n", i + 1, addressBook->contacts[i].name, addressBook->contacts[i].phone, addressBook->contacts[i].email);
                    flag = 1;
                    continue;
                }
            }
            if (!flag)
            {
                printf("Not Found!\n");
            }
        }

        else if (choice == 3)
        {
            printf("Enter Your Email: ");
            scanf(" %[^\n]", email);
            for (int i = 0; i < count; i++)
            {
                if (strcmp(addressBook->contacts[i].email, email) == 0)
                {
                    printf("%d\t %s\t %s\t %s\n", i + 1, addressBook->contacts[i].name, addressBook->contacts[i].phone, addressBook->contacts[i].email);
                    flag = 1;
                    continue;
                }
            }
            if (!flag)
            {
                printf("Not Found!\n");
            }
        }

        else
        {
            printf("\n--------------------------\n");
            printf("\nInvalid Choice! Enter Again\n");
        }

    } while (choice != 4);
}

void editContact(AddressBook *addressBook)
{
    /* Define the logic for Editcontact */
    char searchkey[50];
    int count = addressBook->contactCount;

    int choice;
    do
    {
        printf("\n--------------------------\n");
        printf("Enter Search By: \n");
        printf("1).Name\n2).Phone\n3).Email\n4).Back To Menu\n");
        printf("--------------------------\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        if (choice == 4)
        {
            return;
        }

        int foundcount = 0;
        int foundindex[100];

        printf("Enter name/phone/email to edit : \n");
        scanf(" %[^\n]", searchkey);

        for (int i = 0; i < addressBook->contactCount; i++)
        {
            int match = 0;

            if (choice == 1 && strcasecmp(addressBook->contacts[i].name, searchkey) == 0)
            {
                match = 1;
            }

            else if (choice == 2 && strcmp(addressBook->contacts[i].phone, searchkey) == 0)
            {
                match = 1;
            }

            else if (choice == 3 && strcasecmp(addressBook->contacts[i].email, searchkey) == 0)
            {
                match = 1;
            }

            if (match)
            {
                foundindex[foundcount++] = i; // separate array used to store duplicates
                printf("[%d] %s | %s | %s\n", foundcount,
                       addressBook->contacts[i].name,
                       addressBook->contacts[i].phone,
                       addressBook->contacts[i].email);
            }
        }
        if (foundcount == 0)
        {
            printf("---Contact Not Found Can You Please Enter Again---\n");
            continue;
        }

        int select;
        if (foundcount > 1)
        {
            printf("\nMultiple contacts found! Choose which one to edit (1-%d): ", foundcount);
            scanf("%d", &select);
            if (select < 1 || select > foundcount)
            {
                printf("Invalid choice.\n");
                continue;
            }
        }
        else
        {
            select = 1; // if thers is only one contact present means by default select is 1.
        }

        int index = foundindex[select - 1];

        printf("\nEditing Contact:\n");
        printf("%s | %s | %s\n",
               addressBook->contacts[index].name,
               addressBook->contacts[index].phone,
               addressBook->contacts[index].email);

        int editChoice;
        printf("\nWhat do you want to update?\n");
        printf("1).Name\n2).Phone\n3).Email\n");
        printf("Enter your choice: ");
        scanf("%d", &editChoice);

        switch (editChoice)
        {
        case 1:
            printf("Enter new name: ");
            scanf(" %[^\n]", addressBook->contacts[index].name);
            break;

        case 2:
            printf("Enter new phone: ");
            scanf(" %[^\n]", addressBook->contacts[index].phone);
            break;

        case 3:
            printf("Enter new email: ");
            scanf(" %[^\n]", addressBook->contacts[index].email);
            break;

        default:
            printf("Invalid choice!\n");
            break;
        }
        printf("\nContact updated successfully!\n");
        printf("%s | %s | %s\n",
               addressBook->contacts[index].name,
               addressBook->contacts[index].phone,
               addressBook->contacts[index].email);

    } while (choice != 4);
}

void deleteContact(AddressBook *addressBook)
{
    /* Define the logic for deletecontact */

    if (addressBook->contactCount == 0)
    {
        printf("No contacts to delete\n");
    }

    int deletechoice;
    char searchkey[50];
    int foundindex[50];
    int foundcount = 0;

    do
    {
        printf("Select your choice to delete by\n");
        printf("1.Delete By Name\n");
        printf("2.Delete By Phone_num\n");
        printf("3.Delete By Email\n");
        printf("Enter your choice: ");
        scanf("%d", &deletechoice);
    } while (deletechoice < 1 || deletechoice > 3);

    printf("Enter name/phone/email to delete: ");
    scanf(" %[^\n]", searchkey);

    for (int i = 0; i < addressBook->contactCount; i++)
    {
        int match = 0;

        if (deletechoice == 1 && strcasecmp(addressBook->contacts[i].name, searchkey) == 0)
        {
            match = 1;
        }

        else if (deletechoice == 2 && strcmp(addressBook->contacts[i].phone, searchkey) == 0)
        {
            match = 1;
        }

        else if (deletechoice == 3 && strcasecmp(addressBook->contacts[i].email, searchkey) == 0)
        {
            match = 1;
        }

        if (match)
        {
            foundindex[foundcount++] = i; // separate array used to store duplicates
            printf("[%d] %s | %s | %s\n", foundcount,
                   addressBook->contacts[i].name,
                   addressBook->contacts[i].phone,
                   addressBook->contacts[i].email);
        }
    }
    if (foundcount == 0)
    {
        printf("---Contact Not Found Can You Please Enter Again---\n");
    }

    int delChoice = 1;
    if (foundcount > 1)
    {
        printf("\n\nMultiple contacts found! Enter number to delete (1-%d): ", foundcount);
        scanf("%d", &delChoice);

        if (delChoice < 1 || delChoice > foundcount)
        {
            printf("Invalid choice. Deletion cancelled.\n");
            return;
        }
    }

    int k = foundindex[delChoice - 1];

    // shift elements left after deletion
    for (int j = k; j < addressBook->contactCount - 1; j++)
    {
        addressBook->contacts[j] = addressBook->contacts[j + 1];
    }

    addressBook->contactCount--;
    printf("\n---Contact Deleted Successfully---\n");
}
