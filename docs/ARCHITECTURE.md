# Architecture Overview

- **Data structures**: `Yazar` (singly LL), `Ogrenci` (doubly LL), `Kitap` + `KitapOrnek` (singly LL), arrays for `KitapYazar` and `OduncIslem`.
- **Persistence**: CSV files under `data/` are read on startup and written after mutations.
- **Menus**: Main menu drives Students, Books, Authors, and Loan operations.
- **Build**: `make build`, binary goes to `bin/library`.
