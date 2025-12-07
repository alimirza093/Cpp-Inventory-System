#include "Inventory.h"
#include <iostream>
#include <sstream>
#include <iomanip>
#include <cctype>

// Constructor
Inventory::Inventory(const std::string& filename) : filename(filename), nextId(1) {
    loadFromFile();
}

// Destructor
Inventory::~Inventory() {
    saveToFile();
}

// Generate unique ID
int Inventory::generateId() {
    int maxId = 0;
    for (const auto& item : items) {
        if (item.getId() > maxId) {
            maxId = item.getId();
        }
    }
    return maxId + 1;
}

// Find item by ID (non-const)
std::vector<Item>::iterator Inventory::findItemById(int id) {
    return std::find_if(items.begin(), items.end(),
        [id](const Item& item) { return item.getId() == id; });
}

// Find item by ID (const)
std::vector<Item>::const_iterator Inventory::findItemById(int id) const {
    return std::find_if(items.begin(), items.end(),
        [id](const Item& item) { return item.getId() == id; });
}

// Add item to inventory
bool Inventory::addItem(const Item& item) {
    // Check if item with same ID already exists
    if (findItemById(item.getId()) != items.end() && item.getId() != 0) {
        return false;
    }
    
    Item newItem = item;
    if (newItem.getId() == 0) {
        newItem.setId(generateId());
    }
    
    items.push_back(newItem);
    saveToFile();
    return true;
}

// Remove item from inventory
bool Inventory::removeItem(int id) {
    auto it = findItemById(id);
    if (it != items.end()) {
        items.erase(it);
        saveToFile();
        return true;
    }
    return false;
}

// Update item in inventory
bool Inventory::updateItem(int id, const Item& updatedItem) {
    auto it = findItemById(id);
    if (it != items.end()) {
        *it = updatedItem;
        it->setId(id); // Ensure ID doesn't change
        saveToFile();
        return true;
    }
    return false;
}

// Get item by ID (non-const)
Item* Inventory::getItemById(int id) {
    auto it = findItemById(id);
    if (it != items.end()) {
        return &(*it);
    }
    return nullptr;
}

// Get item by ID (const)
const Item* Inventory::getItemById(int id) const {
    auto it = findItemById(id);
    if (it != items.end()) {
        return &(*it);
    }
    return nullptr;
}

// Search items by name
std::vector<Item> Inventory::searchByName(const std::string& name) const {
    std::vector<Item> results;
    std::string lowerName = name;
    std::transform(lowerName.begin(), lowerName.end(), lowerName.begin(), ::tolower);
    
    for (const auto& item : items) {
        std::string itemName = item.getName();
        std::transform(itemName.begin(), itemName.end(), itemName.begin(), ::tolower);
        if (itemName.find(lowerName) != std::string::npos) {
            results.push_back(item);
        }
    }
    return results;
}

// Search items by category
std::vector<Item> Inventory::searchByCategory(const std::string& category) const {
    std::vector<Item> results;
    std::string lowerCategory = category;
    std::transform(lowerCategory.begin(), lowerCategory.end(), lowerCategory.begin(), ::tolower);
    
    for (const auto& item : items) {
        std::string itemCategory = item.getCategory();
        std::transform(itemCategory.begin(), itemCategory.end(), itemCategory.begin(), ::tolower);
        if (itemCategory == lowerCategory) {
            results.push_back(item);
        }
    }
    return results;
}

// Get low stock items
std::vector<Item> Inventory::getLowStockItems(int threshold) const {
    std::vector<Item> results;
    for (const auto& item : items) {
        if (item.getQuantity() <= threshold) {
            results.push_back(item);
        }
    }
    return results;
}

// Display all items
void Inventory::displayAll() const {
    if (items.empty()) {
        std::cout << "\nNo items in inventory.\n" << std::endl;
        return;
    }
    
    std::cout << "\n" << std::string(90, '=') << std::endl;
    std::cout << std::left << std::setw(8) << "ID"
              << std::setw(25) << "Name"
              << std::setw(12) << "Quantity"
              << std::setw(12) << "Price"
              << std::setw(15) << "Category"
              << std::setw(15) << "Total Value"
              << std::endl;
    std::cout << std::string(90, '-') << std::endl;
    
    for (const auto& item : items) {
        item.display();
    }
    
    std::cout << std::string(90, '=') << std::endl;
    std::cout << "Total Items: " << items.size() << std::endl;
    std::cout << "Total Inventory Value: $" << std::fixed << std::setprecision(2) 
              << getTotalInventoryValue() << std::endl;
    std::cout << std::endl;
}

// Display items by category
void Inventory::displayByCategory(const std::string& category) const {
    std::vector<Item> categoryItems = searchByCategory(category);
    
    if (categoryItems.empty()) {
        std::cout << "\nNo items found in category: " << category << "\n" << std::endl;
        return;
    }
    
    std::cout << "\n=== Items in Category: " << category << " ===" << std::endl;
    std::cout << std::left << std::setw(8) << "ID"
              << std::setw(25) << "Name"
              << std::setw(12) << "Quantity"
              << std::setw(12) << "Price"
              << std::setw(15) << "Total Value"
              << std::endl;
    std::cout << std::string(72, '-') << std::endl;
    
    for (const auto& item : categoryItems) {
        std::cout << std::left << std::setw(8) << item.getId()
                  << std::setw(25) << item.getName()
                  << std::setw(12) << item.getQuantity()
                  << std::setw(12) << std::fixed << std::setprecision(2) << item.getPrice()
                  << std::setw(15) << std::fixed << std::setprecision(2) << item.getTotalValue()
                  << std::endl;
    }
    std::cout << std::endl;
}

// Display statistics
void Inventory::displayStatistics() const {
    std::cout << "\n=== Inventory Statistics ===" << std::endl;
    std::cout << "Total Items: " << getItemCount() << std::endl;
    std::cout << "Total Inventory Value: $" << std::fixed << std::setprecision(2) 
              << getTotalInventoryValue() << std::endl;
    
    // Category statistics
    std::vector<std::string> categories;
    for (const auto& item : items) {
        bool found = false;
        for (const auto& cat : categories) {
            if (cat == item.getCategory()) {
                found = true;
                break;
            }
        }
        if (!found) {
            categories.push_back(item.getCategory());
        }
    }
    
    std::cout << "Number of Categories: " << categories.size() << std::endl;
    
    // Low stock items
    std::vector<Item> lowStock = getLowStockItems(10);
    if (!lowStock.empty()) {
        std::cout << "\nLow Stock Items (<= 10): " << lowStock.size() << std::endl;
        for (const auto& item : lowStock) {
            std::cout << "  - " << item.getName() << " (ID: " << item.getId() 
                      << ", Qty: " << item.getQuantity() << ")" << std::endl;
        }
    }
    std::cout << std::endl;
}

// Load inventory from file
bool Inventory::loadInventory() {
    loadFromFile();
    return true;
}

// Save inventory to file
bool Inventory::saveInventory() {
    saveToFile();
    return true;
}

// Load from file (private helper)
void Inventory::loadFromFile() {
    std::ifstream file(filename);
    if (!file.is_open()) {
        // File doesn't exist yet, that's okay
        return;
    }
    
    items.clear();
    std::string line;
    while (std::getline(file, line)) {
        if (!line.empty()) {
            Item item = Item::deserialize(line);
            if (item.getId() != 0) {
                items.push_back(item);
            }
        }
    }
    file.close();
}

// Save to file (private helper)
void Inventory::saveToFile() {
    std::ofstream file(filename, std::ios::trunc);
    if (!file.is_open()) {
        std::cerr << "Error: Could not save inventory to file!" << std::endl;
        return;
    }
    
    for (const auto& item : items) {
        file << item.serialize() << std::endl;
    }
    file.close();
}

// Get item count
int Inventory::getItemCount() const {
    return items.size();
}

// Get total inventory value
double Inventory::getTotalInventoryValue() const {
    double total = 0.0;
    for (const auto& item : items) {
        total += item.getTotalValue();
    }
    return total;
}

// Check if inventory is empty
bool Inventory::isEmpty() const {
    return items.empty();
}

// Clear all items
void Inventory::clear() {
    items.clear();
    saveToFile();
}

