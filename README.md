# Old Book Buy and Sell Management System

A console-based book buying and selling management system developed in C for the Software Development Capstone Project (SE 133).

## Features
- Buyer and seller registration and login
- Seller: add books, delete own books, view own books, view total sales
- Buyer: search books, purchase available books, view total spending
- Guest: view all books and register/login
- File-based persistence using `users.txt` and `books.txt`

## Requirements
- GCC (or another C compiler)
- Visual Studio Code with a C/C++ extension (optional but helpful)

## Compile and run
Open this project folder in VS Code. In the integrated terminal, run:

```bash
gcc -std=c11 -Wall -Wextra main.c -o old_book_system
./old_book_system
```

On Windows (MinGW):

```powershell
gcc -std=c11 -Wall -Wextra main.c -o old_book_system.exe
.\old_book_system.exe
```

The program creates/updates `users.txt` and `books.txt` in the current working directory when data is saved. Keep these files if you want to preserve your test data. They are ignored by Git by default because they may contain account information.

## Project note
This is the original console-based capstone implementation recovered from the supplied project report. It is not a web application. For a public portfolio, use demo accounts and sample data only; do not commit real passwords or personal data.
