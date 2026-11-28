# Address Book Management System (C)

A menu-driven command-line address book written in C. The application stores contacts in memory while it is running and persists them to a CSV file when the user exits.

## Features

- Add a contact with a name, mobile number and email address
- Search contacts by name, mobile number or email address
- Edit a contact's name, mobile number or email address
- Delete a selected contact after confirmation
- List all saved contacts
- Load existing contacts from a CSV file at startup
- Save contacts back to the CSV file on exit

## Project structure

```text
Address_Book/
├── addressbook.c       # Address-book operations and validation
├── addressbook.h       # Structures and function declarations
├── main.c              # Menu and application entry point
├── database.csv        # Example contact data (CSV)
├── Makefile            # Build and clean commands
├── .gitignore          # Generated files excluded from Git
├── .editorconfig       # Consistent editor settings
├── tests/
│   ├── test_addressbook.c
│   └── run_tests.sh
└── README.md
```

## Requirements

- GCC or another C11-compatible compiler
- GNU Make (optional, but recommended)
- Linux, macOS, or Windows with a suitable C development environment (for example, MinGW-w64)

## Build

Open a terminal in the project directory and run:

```bash
make
```

Or compile manually:

```bash
gcc -std=c11 -Wall -Wextra -Wpedantic main.c addressbook.c -o addressbook
```

## Run

Run the executable from the project directory:

```bash
./addressbook
```

On Windows (MinGW), run:

```powershell
.\addressbook.exe
```

**Important:** Run the program from the project directory so that `database.csv` is found in the current working directory. The program writes changes to this file when you select the exit option.

## CSV format

The database uses one contact per line, with three comma-separated fields:

```csv
Name,Mobile,Email
Aarav,9876543210,aarav@example.com
Diya,9123456780,diya@example.com
```

The committed `database.csv` contains fictional example records. Back up this file before experimenting if you want to preserve your own contacts.

## Current validation rules

The current implementation applies these basic checks:

- Names must begin with an uppercase letter and cannot contain digits.
- Mobile numbers must contain 10 digits and begin with a digit from 6 to 9.
- Email validation is a basic format check intended for this learning project; it is not a complete implementation of email-address standards.

## Design notes and limitations

- Contacts are held in a fixed-size array, with a maximum capacity of 100 contacts.
- The CSV format is intentionally simple. It does not support commas or quoted fields inside contact values.
- Data is saved when the user exits through the menu; force-closing the program can lose changes made during that session.
- Input handling and validation can be strengthened further. Automated tests are provided for validation and CSV persistence.
- The project is a learning-oriented console application, not a secure or production-grade contact manager. It stores contact details as plain text.

## Possible future improvements

- Replace fixed-size arrays with dynamically allocated storage
- Add robust line-based input handling and duplicate-contact checks
- Use a standards-compliant CSV parser and stronger email validation
- Save after every successful modification and report persistence errors to the user
- Add automated unit and integration tests
- Add sorting and partial-match search

## Concepts demonstrated

C structures, arrays, pointers, functions, header files, string handling, input validation, file I/O, CSV persistence and menu-driven program design.

## Automated tests

Run the tests without entering any interactive menu input:

```bash
./tests/run_tests.sh
```

The test runner compiles a separate test program and checks name, mobile-number and email validation, plus CSV save/load round-trip behaviour. It uses a temporary test database and removes it when the tests finish.

## Portfolio note

Published for portfolio demonstration and educational review. No separate software license is provided.
