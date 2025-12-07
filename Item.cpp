#include "Item.h"
#include <sstream>
#include <algorithm>
#include <vector>

// Default constructor
Item::Item() : id(0), name(""), quantity(0), price(0.0), category("") {}

// Parameterized constructor
Item::Item(int id, const std::string& name, int quantity, double price, const std::string& category)
    : id(id), name(name), quantity(quantity), price(price), category(category) {}

// Getters
int Item::getId() const {
    return id;
}

std::string Item::getName() const {
    return name;
}

int Item::getQuantity() const {
    return quantity;
}

double Item::getPrice() const {
    return price;
}

std::string Item::getCategory() const {
    return category;
}

double Item::getTotalValue() const {
    return quantity * price;
}

// Setters
void Item::setId(int id) {
    this->id = id;
}

void Item::setName(const std::string& name) {
    this->name = name;
}

void Item::setQuantity(int quantity) {
    this->quantity = (quantity >= 0) ? quantity : 0;
}

void Item::setPrice(double price) {
    this->price = (price >= 0) ? price : 0.0;
}

void Item::setCategory(const std::string& category) {
    this->category = category;
}

// Display methods
void Item::display() const {
    std::cout << std::left << std::setw(8) << id
              << std::setw(25) << name
              << std::setw(12) << quantity
              << std::setw(12) << std::fixed << std::setprecision(2) << price
              << std::setw(15) << category
              << std::setw(15) << std::fixed << std::setprecision(2) << getTotalValue()
              << std::endl;
}

void Item::displaySummary() const {
    std::cout << "\n=== Item Details ===" << std::endl;
    std::cout << "ID: " << id << std::endl;
    std::cout << "Name: " << name << std::endl;
    std::cout << "Quantity: " << quantity << std::endl;
    std::cout << "Price: $" << std::fixed << std::setprecision(2) << price << std::endl;
    std::cout << "Category: " << category << std::endl;
    std::cout << "Total Value: $" << std::fixed << std::setprecision(2) << getTotalValue() << std::endl;
}

// Serialize item to string for file storage
std::string Item::serialize() const {
    std::ostringstream oss;
    oss << id << "|" << name << "|" << quantity << "|" 
        << std::fixed << std::setprecision(2) << price << "|" << category;
    return oss.str();
}

// Deserialize string to item
Item Item::deserialize(const std::string& data) {
    std::istringstream iss(data);
    std::string token;
    std::vector<std::string> tokens;
    
    while (std::getline(iss, token, '|')) {
        tokens.push_back(token);
    }
    
    if (tokens.size() >= 5) {
        int id = std::stoi(tokens[0]);
        std::string name = tokens[1];
        int quantity = std::stoi(tokens[2]);
        double price = std::stod(tokens[3]);
        std::string category = tokens[4];
        return Item(id, name, quantity, price, category);
    }
    
    return Item();
}

// Operators
bool Item::operator==(const Item& other) const {
    return id == other.id;
}

bool Item::operator<(const Item& other) const {
    return id < other.id;
}

