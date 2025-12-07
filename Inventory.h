#ifndef INVENTORY_H
#define INVENTORY_H

#include "Item.h"
#include <vector>
#include <string>
#include <fstream>
#include <algorithm>

class Inventory {
private:
    std::vector<Item> items;
    std::string filename;
    int nextId;
    
    // Helper methods
    int generateId();
    void loadFromFile();
    void saveToFile();
    std::vector<Item>::iterator findItemById(int id);
    std::vector<Item>::const_iterator findItemById(int id) const;

public:
    // Constructor
    Inventory(const std::string& filename = "inventory.txt");
    
    // Destructor
    ~Inventory();
    
    // CRUD Operations
    bool addItem(const Item& item);
    bool removeItem(int id);
    bool updateItem(int id, const Item& updatedItem);
    Item* getItemById(int id);
    const Item* getItemById(int id) const;
    
    // Search and Filter
    std::vector<Item> searchByName(const std::string& name) const;
    std::vector<Item> searchByCategory(const std::string& category) const;
    std::vector<Item> getLowStockItems(int threshold = 10) const;
    
    // Display Operations
    void displayAll() const;
    void displayByCategory(const std::string& category) const;
    void displayStatistics() const;
    
    // File Operations
    bool loadInventory();
    bool saveInventory();
    
    // Utility
    int getItemCount() const;
    double getTotalInventoryValue() const;
    bool isEmpty() const;
    void clear();
};

#endif // INVENTORY_H

