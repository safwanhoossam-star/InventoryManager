#include "Inventory.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <limits>

using namespace std;

void saveInventory(const vector<Product>& inventory) {
    ofstream file(FILENAME);
    if (!file.is_open()) {
        cout << "Error: Could not open file for saving!" << endl;
        return;
    }
    for (const auto& p : inventory) {
        file << p.id << "," << p.name << "," << p.quantity << "," << p.price << "\n";
    }
    file.close();
}

void loadInventory(vector<Product>& inventory) {
    ifstream file(FILENAME);
    if (!file.is_open()) {
        return;
    }
    string line;
    while (getline(file, line)) {
        if (line.empty()) continue;
        stringstream ss(line);
        string idStr, name, qtyStr, priceStr;

        getline(ss, idStr, ',');
        getline(ss, name, ',');
        getline(ss, qtyStr, ',');
        getline(ss, priceStr, ',');

        Product p;
        p.id = stoi(idStr);
        p.name = name;
        p.quantity = stoi(qtyStr);
        p.price = stod(priceStr);
        inventory.push_back(p);
    }
    file.close();
}

void updateStock(vector<Product>& inventory) {
    if (inventory.empty()) {
        cout << "Inventory is empty. Nothing to update." << endl;
        return;
    }

    int targetId;
    cout << "Enter Product ID: ";
    cin >> targetId;

    if (cin.fail()) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid ID!" << endl;
        return;
    }

    for (auto& p : inventory) {
        if (p.id == targetId) {
            cout << "Selected: " << p.name << " | Current Qty: " << p.quantity << endl;
            cout << "1. Restock (Add quantity)\n";
            cout << "2. Sell (Subtract quantity)\n";
            cout << "Choose action: ";
            int action;
            cin >> action;

            int amount;
            cout << "Enter amount: ";
            cin >> amount;

            if (cin.fail() || amount <= 0) {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "Invalid amount! Must be a positive number." << endl;
                return;
            }

            if (action == 1) {
                p.quantity += amount;
                saveInventory(inventory);
                cout << "Restocked! New quantity: " << p.quantity << endl;
            } else if (action == 2) {
                if (amount > p.quantity) {
                    cout << "Error: Not enough stock! Available: " << p.quantity << endl;
                } else {
                    p.quantity -= amount;
                    saveInventory(inventory);
                    double totalSale = amount * p.price;
                    cout << "Sold " << amount << " unit(s) for " << totalSale << " EGP. Remaining: " << p.quantity << endl;
                }
            } else {
                cout << "Invalid action." << endl;
            }
            return;
        }
    }

    cout << "Product with ID " << targetId << " not found." << endl;
}

void showLowStock(const vector<Product>& inventory) {
    cout << "\n--- Low Stock Alert (Qty < " << LOW_STOCK_THRESHOLD << ") ---" << endl;
    bool found = false;
    for (const auto& p : inventory) {
        if (p.quantity < LOW_STOCK_THRESHOLD) {
            cout << "ALERT -> ID: " << p.id
                 << " | Name: " << p.name
                 << " | Qty: " << p.quantity << endl;
            found = true;
        }
    }
    if (!found) {
        cout << "All products have sufficient stock." << endl;
    }
}
