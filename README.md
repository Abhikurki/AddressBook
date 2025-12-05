# 📖 Address Book Management System (C Project)

A simple and efficient **Address Book Application in C** that allows
users to create, view, search, edit, delete, and store contacts.\
The project uses **file handling**, **structures**, **dynamic data
management**, and **modular programming**.

## 🚀 Features

### ✔️ Create New Contact

-   Add **Name**, **Phone Number**, and **Email**\
-   Input validation for all fields\
-   Prevents duplicate phone numbers & emails

### 🔍 Search Contact

Search by: - Name\
- Phone number\
- Email

### ✏️ Edit Contact

-   Edit an existing contact\
-   Supports editing multiple matches\
-   Update name, phone number, or email

### ❌ Delete Contact

-   Delete using name/phone/email\
-   Handles duplicate matches\
-   Safely removes and shifts contacts

### 📑 List All Contacts

Sort contacts by: - Name\
- Phone\
- Email\
- Default order (no sort)

### 💾 Save & Load Contacts

-   Contacts stored in **contacts.csv**\
-   Auto-loading on program start\
-   Saves count + individual contacts

## 📁 Project Structure

    📦 AddressBook
    ├── main.c
    ├── contact.c
    ├── contact.h
    ├── file.c
    ├── file.h
    ├── populate.c
    ├── populate.h
    ├── contacts.csv   (auto-generated after saving)
    └── README.md

## 🛠️ How It Works

### **1. Structures**

``` c
typedef struct {
    char name[50];
    char phone[20];
    char email[50];
} Contact;

typedef struct {
    Contact contacts[100];
    int contactCount;
} AddressBook;
```

### **2. Modular Functions**

-   Create contact → `createContact()`
-   Search → `searchContact()`
-   Edit → `editContact()`
-   Delete → `deleteContact()`
-   List → `listContacts()`
-   Save/Load → `saveContactsToFile()`, `loadContactsFromFile()`

## 📦 Installation & Compilation

### **Compile**

``` bash
gcc main.c contact.c file.c populate.c -o address_book
```

### **Run**

``` bash
./address_book
```

## 📝 Sample Menu

    Address Book Menu:
    1. Create contact
    2. Search contact
    3. Edit contact
    4. Delete contact
    5. List all contacts
    6. Save contacts
    7. Exit
    Enter your choice:

## 🗂️ File Storage Format (contacts.csv)

Example:

    #3
    John Doe,9876543210,john@example.com
    Alice,9988776655,alice@example.com
    Bob,8877665544,bob@example.com

## 🧪 Dummy Data (Optional for Testing)

Enable inside `initialize()`:

``` c
populateAddressBook(addressBook);
```

## 🧑‍💻 Author

**Abhishek Y**\
Address Book Project --- C Programming

## ⭐ Future Enhancements

-   Dynamic memory allocation (instead of static arrays)\
-   Export contacts in JSON format\
-   CLI colored UI\
-   Search suggestions\
-   Encryption for contact file
