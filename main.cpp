#include "Inventory.h"
#include <iostream>
#include <iomanip>
#include <limits>
#include <cctype>

// Function prototypes
void displayMenu();
void addItemMenu(Inventory& inventory);
void updateItemMenu(Inventory& inventory);
void deleteItemMenu(Inventory& inventory);
void searchItemMenu(Inventory& inventory);
void viewItemMenu(Inventory& inventory);
void clearScreen();
void pauseScreen();
int getIntInput(const std::string& prompt);
double getDoubleInput(const std::string& prompt);
std::string getStringInput(const std::string& prompt);

int main() {
    Inventory inventory("inventory.txt");
    int choice;
    bool running = true;
    
    std::cout << "\n";
    std::cout << "========================================" << std::endl;
    std::cout << "   INVENTORY MANAGEMENT SYSTEM" << std::endl;
    std::cout << "========================================" << std::endl;
    std::cout << "\nWelcome! Loading inventory from file...\n" << std::endl;
    
    inventory.loadInventory();
    
    while (running) {
        displayMenu();
        std::cout << "Enter your choice: ";
        std::cin >> choice;
        
        // Clear input buffer
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        
        switch (choice) {
            case 1:
                addItemMenu(inventory);
                break;
            case 2:
                viewItemMenu(inventory);
                break;
            case 3:
                updateItemMenu(inventory);
                break;
            case 4:
                deleteItemMenu(inventory);
                break;
            case 5:
                searchItemMenu(inventory);
                break;
            case 6:
                inventory.displayStatistics();
                pauseScreen();
                break;
            case 7:
                inventory.saveInventory();
                std::cout << "\nInventory saved successfully!\n" << std::endl;
                pauseScreen();
                break;
            case 8:
                inventory.loadInventory();
                std::cout << "\nInventory reloaded from file!\n" << std::endl;
                pauseScreen();
                break;
            case 9:
                running = false;
                inventory.saveInventory();
                std::cout << "\nThank you for using Inventory Management System!" << std::endl;
                std::cout << "All data has been saved.\n" << std::endl;
                break;
            default:
                std::cout << "\nInvalid choice! Please try again.\n" << std::endl;
                pauseScreen();
                break;
        }
    }
    
    return 0;
}

void displayMenu() {
    clearScreen();
    std::cout << "\n";
    std::cout << "========================================" << std::endl;
    std::cout << "   INVENTORY MANAGEMENT SYSTEM" << std::endl;
    std::cout << "========================================" << std::endl;
    std::cout << "\n1. Add New Item" << std::endl;
    std::cout << "2. View Items" << std::endl;
    std::cout << "3. Update Item" << std::endl;
    std::cout << "4. Delete Item" << std::endl;
    std::cout << "5. Search Items" << std::endl;
    std::cout << "6. View Statistics" << std::endl;
    std::cout << "7. Save Inventory" << std::endl;
    std::cout << "8. Reload Inventory" << std::endl;
    std::cout << "9. Exit" << std::endl;
    std::cout << "\n";
}

void addItemMenu(Inventory& inventory) {
    clearScreen();
    std::cout << "\n=== Add New Item ===" << std::endl;
    
    std::string name = getStringInput("Enter item name: ");
    if (name.empty()) {
        std::cout << "\nItem name cannot be empty!\n" << std::endl;
        pauseScreen();
        return;
    }
    
    int quantity = getIntInput("Enter quantity: ");
    if (quantity < 0) {
        std::cout << "\nQuantity cannot be negative!\n" << std::endl;
        pauseScreen();
        return;
    }
    
    double price = getDoubleInput("Enter price per unit: $");
    if (price < 0) {
        std::cout << "\nPrice cannot be negative!\n" << std::endl;
        pauseScreen();
        return;
    }
    
    std::string category = getStringInput("Enter category: ");
    if (category.empty()) {
        category = "Uncategorized";
    }
    
    Item newItem(0, name, quantity, price, category);
    
    if (inventory.addItem(newItem)) {
        std::cout << "\nItem added successfully!" << std::endl;
        newItem.displaySummary();
    } else {
        std::cout << "\nError: Failed to add item!\n" << std::endl;
    }
    
    pauseScreen();
}

void updateItemMenu(Inventory& inventory) {
    clearScreen();
    std::cout << "\n=== Update Item ===" << std::endl;
    
    if (inventory.isEmpty()) {
        std::cout << "\nNo items in inventory to update.\n" << std::endl;
        pauseScreen();
        return;
    }
    
    int id = getIntInput("Enter item ID to update: ");
    const Item* existingItem = inventory.getItemById(id);
    
    if (!existingItem) {
        std::cout << "\nItem with ID " << id << " not found!\n" << std::endl;
        pauseScreen();
        return;
    }
    
    std::cout << "\nCurrent item details:" << std::endl;
    existingItem->displaySummary();
    
    std::cout << "\nEnter new details (press Enter to keep current value):" << std::endl;
    
    std::string name = getStringInput("Enter new name: ");
    if (name.empty()) {
        name = existingItem->getName();
    }
    
    std::string quantityStr = getStringInput("Enter new quantity: ");
    int quantity;
    if (quantityStr.empty()) {
        quantity = existingItem->getQuantity();
    } else {
        quantity = std::stoi(quantityStr);
        if (quantity < 0) {
            std::cout << "Invalid quantity. Keeping current value." << std::endl;
            quantity = existingItem->getQuantity();
        }
    }
    
    std::string priceStr = getStringInput("Enter new price: $");
    double price;
    if (priceStr.empty()) {
        price = existingItem->getPrice();
    } else {
        price = std::stod(priceStr);
        if (price < 0) {
            std::cout << "Invalid price. Keeping current value." << std::endl;
            price = existingItem->getPrice();
        }
    }
    
    std::string category = getStringInput("Enter new category: ");
    if (category.empty()) {
        category = existingItem->getCategory();
    }
    
    Item updatedItem(id, name, quantity, price, category);
    
    if (inventory.updateItem(id, updatedItem)) {
        std::cout << "\nItem updated successfully!" << std::endl;
        updatedItem.displaySummary();
    } else {
        std::cout << "\nError: Failed to update item!\n" << std::endl;
    }
    
    pauseScreen();
}

void deleteItemMenu(Inventory& inventory) {
    clearScreen();
    std::cout << "\n=== Delete Item ===" << std::endl;
    
    if (inventory.isEmpty()) {
        std::cout << "\nNo items in inventory to delete.\n" << std::endl;
        pauseScreen();
        return;
    }
    
    int id = getIntInput("Enter item ID to delete: ");
    const Item* item = inventory.getItemById(id);
    
    if (!item) {
        std::cout << "\nItem with ID " << id << " not found!\n" << std::endl;
        pauseScreen();
        return;
    }
    
    std::cout << "\nItem to be deleted:" << std::endl;
    item->displaySummary();
    
    std::string confirm = getStringInput("\nAre you sure you want to delete this item? (yes/no): ");
    
    if (confirm == "yes" || confirm == "Yes" || confirm == "YES" || confirm == "y" || confirm == "Y") {
        if (inventory.removeItem(id)) {
            std::cout << "\nItem deleted successfully!\n" << std::endl;
        } else {
            std::cout << "\nError: Failed to delete item!\n" << std::endl;
        }
    } else {
        std::cout << "\nDeletion cancelled.\n" << std::endl;
    }
    
    pauseScreen();
}

void searchItemMenu(Inventory& inventory) {
    clearScreen();
    std::cout << "\n=== Search Items ===" << std::endl;
    std::cout << "1. Search by Name" << std::endl;
    std::cout << "2. Search by Category" << std::endl;
    std::cout << "3. View Low Stock Items" << std::endl;
    std::cout << "4. Back to Main Menu" << std::endl;
    std::cout << "\nEnter your choice: ";
    
    int choice;
    std::cin >> choice;
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    
    std::vector<Item> results;
    
    switch (choice) {
        case 1: {
            std::string name = getStringInput("\nEnter item name to search: ");
            results = inventory.searchByName(name);
            break;
        }
        case 2: {
            std::string category = getStringInput("\nEnter category to search: ");
            results = inventory.searchByCategory(category);
            break;
        }
        case 3: {
            int threshold = getIntInput("\nEnter stock threshold (default 10): ");
            if (threshold <= 0) threshold = 10;
            results = inventory.getLowStockItems(threshold);
            std::cout << "\n=== Low Stock Items (<= " << threshold << ") ===" << std::endl;
            break;
        }
        case 4:
            return;
        default:
            std::cout << "\nInvalid choice!\n" << std::endl;
            pauseScreen();
            return;
    }
    
    if (results.empty()) {
        std::cout << "\nNo items found.\n" << std::endl;
    } else {
        std::cout << "\n" << std::string(90, '=') << std::endl;
        std::cout << std::left << std::setw(8) << "ID"
                  << std::setw(25) << "Name"
                  << std::setw(12) << "Quantity"
                  << std::setw(12) << "Price"
                  << std::setw(15) << "Category"
                  << std::setw(15) << "Total Value"
                  << std::endl;
        std::cout << std::string(90, '-') << std::endl;
        
        for (const auto& item : results) {
            item.display();
        }
        std::cout << std::string(90, '=') << std::endl;
        std::cout << "Found " << results.size() << " item(s).\n" << std::endl;
    }
    
    pauseScreen();
}

void viewItemMenu(Inventory& inventory) {
    clearScreen();
    std::cout << "\n=== View Items ===" << std::endl;
    std::cout << "1. View All Items" << std::endl;
    std::cout << "2. View by Category" << std::endl;
    std::cout << "3. View Item by ID" << std::endl;
    std::cout << "4. Back to Main Menu" << std::endl;
    std::cout << "\nEnter your choice: ";
    
    int choice;
    std::cin >> choice;
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    
    switch (choice) {
        case 1:
            inventory.displayAll();
            break;
        case 2: {
            std::string category = getStringInput("\nEnter category: ");
            inventory.displayByCategory(category);
            break;
        }
        case 3: {
            int id = getIntInput("\nEnter item ID: ");
            const Item* item = inventory.getItemById(id);
            if (item) {
                item->displaySummary();
            } else {
                std::cout << "\nItem with ID " << id << " not found!\n" << std::endl;
            }
            break;
        }
        case 4:
            return;
        default:
            std::cout << "\nInvalid choice!\n" << std::endl;
            break;
    }
    
    pauseScreen();
}

void clearScreen() {
    #ifdef _WIN32
        (void)system("cls");
    #else
        (void)system("clear");
    #endif
}

void pauseScreen() {
    std::cout << "\nPress Enter to continue...";
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    std::cin.get();
}

int getIntInput(const std::string& prompt) {
    int value;
    std::cout << prompt;
    while (!(std::cin >> value)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Please enter a number: ";
    }
    return value;
}

double getDoubleInput(const std::string& prompt) {
    double value;
    std::cout << prompt;
    while (!(std::cin >> value)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Please enter a number: ";
    }
    return value;
}

std::string getStringInput(const std::string& prompt) {
    std::string value;
    std::cout << prompt;
    std::getline(std::cin, value);
    // Trim whitespace
    if (!value.empty()) {
        size_t start = value.find_first_not_of(" \t\n\r");
        size_t end = value.find_last_not_of(" \t\n\r");
        if (start != std::string::npos && end != std::string::npos) {
            value = value.substr(start, end - start + 1);
        } else {
            value = "";
        }
    }
    return value;
}

