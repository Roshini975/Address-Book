# Address Book Management System in C

## 📌 Project Overview

The **Address Book Management System** is a menu-driven application developed using C programming. It allows users to manage contact information efficiently through a simple command-line interface.

The application supports creating, searching, editing, deleting, and listing contacts. It also provides sorting functionality and file handling to save contact information.

## 🎯 Objectives

- Develop a contact management application using C.
- Implement CRUD operations (Create, Read, Update, Delete).
- Organize contact information using structures.
- Implement sorting using standard library functions.
- Store contact details using file handling.

## 🛠️ Technologies Used

- **Programming Language:** C
- **Data Structures:** Structures, Arrays
- **Concepts:** Pointers, Functions, String Manipulation, File Handling
- **Sorting:** `qsort()`
- **Compiler:** GCC

## ⚙️ Features

### 1. Create Contact
- Add new contact details.
- Store name, phone number, and email.
- Supports names containing spaces.
- Checks for empty names and maximum contact capacity.

### 2. Search Contact
- Search contacts using names.
- Supports partial name matching.
- Displays matching contact details.

### 3. Edit Contact
- Modify existing contact information.
- Update name, phone number, or email.
- Leave fields blank to retain existing information.

### 4. Delete Contact
- Delete a contact using its name.
- Automatically shifts remaining contacts to maintain the array.

### 5. List Contacts
- Display all available contacts.
- Sort contacts using:
  - Name
  - Phone number
  - Email address

### 6. File Handling
- Save contact details into `contacts.txt`.
- Store contact count and individual contact information.
- Includes functionality to load saved contacts from a file.

## 🧠 Implementation Details

### Structure Definition

The project uses two main structures:

**Contact**
- Name
- Phone number
- Email address

**AddressBook**
- Array of contacts
- Total contact count

### Sorting

The project uses the C standard library `qsort()` function with custom comparison functions to sort contacts by name, phone number, or email.

### File Handling

The application uses:
- `fopen()` to open files.
- `fprintf()` to write contact details.
- `fgets()` to read contact details.
- `fclose()` to close files.

## 📂 Project Structure

```text
AddressBook/
│
├── main.c
├── contact.c
├── contact.h
├── file.c
├── file.h
├── populate.c
├── populate.h
└── README.md
```

## 🚀 Compilation and Execution

### Step 1: Compile

```bash
gcc main.c contact.c file.c populate.c -o addressbook
```

### Step 2: Run

**Linux:**
```bash
./addressbook
```

**Windows:**
```bash
addressbook.exe
```

## 📋 Application Menu

| Option | Operation |
|---|---|
| 1 | Create Contact |
| 2 | Search Contact |
| 3 | Edit Contact |
| 4 | Delete Contact |
| 5 | List All Contacts |
| 6 | Save and Exit |

## 📊 Sample Contact Data

The application initializes with sample contacts, including:

| Name | Phone | Email |
|---|---|---|
| John Doe | 1234567890 | john@example.com |
| Alice Smith | 0987654321 | alice@example.com |
| Bob Johnson | 1112223333 | bob@company.com |

## 📚 Concepts Learned

- C structures and arrays
- Pointers and function modularity
- CRUD operations
- String manipulation
- File handling
- Sorting using `qsort()`
- Dynamic input handling with `fgets()`
- Modular programming

## 👩‍💻 Author

**Roshini M**

GitHub: [Roshini975](https://github.com/Roshini975)

---

⭐ If you find this project useful, feel free to explore the source code and learn about contact management using C.
