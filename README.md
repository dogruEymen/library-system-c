# Library Management System (C)

A console-based library management system in C with file-backed persistence and linked-list data structures.
Features include student, author, and book management; book copy tracking; and loan/return operations.

## ✨ Highlights
- Singly/Doubly linked lists for core entities
- CSV-based storage for portability
- Borrow/return flow with timestamped operations
- Clean project structure with Makefile

## 📦 Project Structure
```text
.
├── src/
│   └── main.c
├── data/
│   ├── Kitaplar.csv
│   ├── KitapOrnekleri.csv
│   ├── KitapYazar.csv
│   ├── OduncIslemleri.csv
│   ├── Ogrenciler.csv
│   └── Yazarlar.csv
├── docs/
├── bin/
├── Makefile
├── .gitignore
└── LICENSE
```

## 🚀 Build & Run
```bash
make run
```

This compiles `src/main.c` and runs the binary at `bin/library`.

## 🔧 Data Files
The app reads/writes CSV files in `data/`. Ensure these files exist before running, or the program will create them on first save.

## 🧪 Example Operations
- Add/list/update/delete students, books, and authors
- Match books to authors (ISBN ↔ AuthorID)
- Lend/return books; the status of a specific copy (e.g., `ISBN_1`) changes between `Rafta` and `<OgrNo>`

## 📝 License
MIT — see `LICENSE`.
