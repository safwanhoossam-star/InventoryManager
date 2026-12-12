# Inventory Management System (C++)

A command-line inventory management application built in C++ with persistent CSV file storage.

## Features
- Add new products with ID, name, quantity, and price.
- View all current products in inventory.
- Restock existing items or process sales with stock-availability validation.
- Low-stock alerts for items below the threshold.
- Automatic saving and loading via `inventory.csv`.

## Project Structure
- `Product.h`: Defines the `Product` data structure.
- `Inventory.h` & `Inventory.cpp`: Handles file persistence, stock updates, and low-stock checks.
- `main.cpp`: Provides the interactive console menu and input validation.

## Build and Run
```bash
g++ main.cpp Inventory.cpp -o main.exe
./main.exe
```
