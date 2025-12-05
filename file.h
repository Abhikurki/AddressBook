/*
-----------------------------------------------------------------------------------------------------------------------------------
Author        : Abhishek Y
Date          : 08/11/2025
File Name     : file.h
Description   : Header file for file handling operations in the Address Book Project.
                This file provides function declarations for saving and loading
                contact information to and from a file. These operations ensure
                that user data is stored persistently and can be retrieved across
                program executions.
-----------------------------------------------------------------------------------------------------------------------------------
*/

#ifndef FILE_H
#define FILE_H

#include "contact.h"

void saveContactsToFile(AddressBook *addressBook);
void loadContactsFromFile(AddressBook *addressBook);

#endif
