# Inverted Search System

## Overview

The **Inverted Search System** is a C-based project designed to manage and search textual data efficiently. It uses **linked lists** and **hash tables** to create an **inverted index**, allowing quick word-based searches, along with robust file handling and validation features.

This project demonstrates fundamental **data structures** concepts and **file operations** in C, while providing a practical system for database-like text management.

---

## Features

* **Create Database**: Insert and store records from files into a linked list.
* **Display Records**: View all stored records neatly.
* **Search Word**: Perform fast searches using an inverted index via a hash table.
* **Update Records**: Modify existing records safely.
* **Save & Load**: Persist database to `.txt` files and load them back.
* **Validation**: Ensure correct file types and prevent duplicate entries.

---

## Folder Structure

```
project/
│
├─ main.c         # Main program file with menu and workflow
├─ create.c       # Functions to create and insert data
├─ display.c      # Functions to display records
├─ save.c         # Functions to save/load database to/from file
├─ search.c       # Functions for inverted search
├─ update.c       # Functions to update existing records
├─ validate.c     # File validation and duplicate checking
├─ IS.h           # Header file with structures and function declarations
├─ Makefile       # Build instructions
└─ README.md      # Project documentation
```

---


## Compilation Instructions

1. **Build the project**:

```bash
make
```

2. **Run the executable**:

```bash
make run
```

or

```bash
./a.out
```

3. **Clean object files**:

```bash
make clean
```

4. **Remove executable**:

```bash
make mrproper
```

---

## Sample Input / Output

**Menu Example:**

```
1. Create Database
2. Display Records
3. Search Word
4. Update Record
5. Save Database
6. Exit
Enter your choice: 1
```

**Creating a Record:**

```
Enter file name: sample.txt
Record added successfully!
```

**Searching a Word:**

```
Enter the word you want to search: apple
Word found in record: sample.txt
```

**Displaying Records:**

```
Record 1: sample.txt
- apple
- banana
- mango
```

---

## Dependencies

* GCC Compiler
* Standard C Libraries: `stdio.h`, `string.h`, `ctype.h`

---

## Author

**Gaddam Manisha**

* Embedded systems trainee at Emertxe Institute for Embedded Systems

---

## Notes

* Only `.txt` files are supported for input and output.
* Duplicate records are automatically prevented.
* Modular structure allows easy addition of new modules like `delete.c`.
* Optimized search using inverted indexing with hash tables.

---