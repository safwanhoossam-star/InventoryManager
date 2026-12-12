#include <iostream>
#include <vector>
#include <string>
#include <limits>
#include "Product.h"
#include "Inventory.h"

using namespace std;

int main() {
    vector<Product> inventory;
    loadInventory(inventory);

    int choice = 0;

    while (true) {
        cout << "\n=== Inventory Management System ===" << endl;
        cout << "1. Add New Product" << endl;
        cout << "2. Show All Products" << endl;
        cout << "3. Restock / Sell Product" << endl;
        cout << "4. Low Stock Alert" << endl;
        cout << "5. Exit" << endl;
        cout << "Choose an option: ";
        cin >> choice;

        if (cin.fail()) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid input! Please enter a number." << endl;
            continue;
        }

        if (choice == 1) {
            Product p;
            cout << "Enter Product ID: ";
            cin >> p.id;
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Enter Product Name: ";
            getline(cin, p.name);
            cout << "Enter Quantity: ";
            cin >> p.quantity;
            cout << "Enter Price: ";
            cin >> p.price;

            inventory.push_back(p);
            saveInventory(inventory);
            cout << "Product added and saved!" << endl;
        }
        else if (choice == 2) {
            cout << "\n--- Current Inventory ---" << endl;
            if (inventory.empty()) {
                cout << "Inventory is empty." << endl;
            } else {
                for (const auto& p : inventory) {
                    cout << "ID: " << p.id
                         << " | Name: " << p.name
                         << " | Qty: " << p.quantity
                         << " | Price: " << p.price << " EGP" << endl;
                }
            }
        }
        else if (choice == 3) {
            updateStock(inventory);
        }
        else if (choice == 4) {
            showLowStock(inventory);
        }
        else if (choice == 5) {
            cout << "Exiting program. Goodbye!" << endl;
            break;
        }
        else {
            cout << "Invalid choice. Try again." << endl;
        }
    }

    return 0;
}
