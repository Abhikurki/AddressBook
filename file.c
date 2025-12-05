/*
-----------------------------------------------------------------------------------------------------------------------------------
Author        : Abhishek Y
Date          : 08/11/2025
File Name     : file.c
Description   : Implementation of the Address Book Project.
                This program allows users to save and load,
                The data is managed dynamically and can
                be stored or retrieved efficiently.
-------------------------------------------------------------------------------------------------------------------------------------
*/

#include <stdio.h>
#include "file.h"

void saveContactsToFile(AddressBook *addressBook)
{
    FILE *fptr = fopen("contacts.csv", "w");
    fprintf(fptr, "#%d\n", addressBook->contactCount);
    for (int i = 0; i < addressBook->contactCount; i++)
    {
        fprintf(fptr, "%s,%s,%s\n", addressBook->contacts[i].name, addressBook->contacts[i].phone, addressBook->contacts[i].email);
    }

    fclose(fptr);
}

void loadContactsFromFile(AddressBook *addressBook)
{
    FILE *fptr = fopen("contacts.csv", "r");
    fscanf(fptr, "#%d\n", &addressBook->contactCount);
    for (int i = 0; i < addressBook->contactCount; i++)
    {
        fscanf(fptr, "%[^,],%[^,],%[^\n]\n", addressBook->contacts[i].name, addressBook->contacts[i].phone, addressBook->contacts[i].email);
    }

    fclose(fptr);
}
