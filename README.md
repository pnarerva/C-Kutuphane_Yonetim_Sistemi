# Library Management System

A console app written in C for managing a library's books, members and loans. The menus are in Turkish.

[Türkçe README](README.tr.md)

## Features

**Admins**

- Add users as students or staff
- Add, update and delete books
- List all books and users
- See overdue books and how many days late they are

**Members**

- Search for books by genre, author or title
- Borrow up to 3 books at a time, for 15 days each
- Return books
- See their borrowed books and how long they have had them

## How it works

The program uses only the C standard library. Records are kept in arrays of structs and saved to three binary files, which are created when needed:

| File | Contents |
| --- | --- |
| `kullanicilar.dat` | Users |
| `kitaplar.dat` | Books |
| `oduncler.dat` | Loans |

It holds up to 500 books and 101 users, including the admin.

## Getting started

You need GCC or another C compiler.

```bash
git clone https://github.com/pnarerva/library-management-system.git
cd library-management-system
gcc -o library kutuphane_proje.c
./library
```

On Windows, run `library.exe` instead of `./library`.

The first run creates two accounts and one sample book:

| Role | Username | Password |
| --- | --- | --- |
| Admin | `admin` | `admin123` |
| Student | `ogrenci1` | `ogrenci1` |

Use English letters when you type, for example `ogrenci` instead of `öğrenci`. When you borrow a book, write its title and author in lowercase.

> This is a learning project. Passwords are stored as plain text, so don't reuse a real one.
