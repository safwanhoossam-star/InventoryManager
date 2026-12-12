#ifndef INVENTORY_H
#define INVENTORY_H

#include <vector>
#include <string>
#include "Product.h"

const std::string FILENAME = "inventory.csv";
const int LOW_STOCK_THRESHOLD = 5;

void saveInventory(const std::vector<Product>& inventory);
void loadInventory(std::vector<Product>& inventory);
void updateStock(std::vector<Product>& inventory);
void showLowStock(const std::vector<Product>& inventory);

#endif
