#ifndef ITEM_H
#define ITEM_H

#include <string>
#include <iostream>
#include <iomanip>

class Item {
private:
    int id;
    std::string name;
    int quantity;
    double price;
    std::string category;

public:
    // Constructors
    Item();
    Item(int id, const std::string& name, int quantity, double price, const std::string& category);
    
    // Getters
    int getId() const;
    std::string getName() const;
    int getQuantity() const;
    double getPrice() const;
    std::string getCategory() const;
    double getTotalValue() const;
    
    // Setters
    void setId(int id);
    void setName(const std::string& name);
    void setQuantity(int quantity);
    void setPrice(double price);
    void setCategory(const std::string& category);
    
    // Display methods
    void display() const;
    void displaySummary() const;
    
    // File operations
    std::string serialize() const;
    static Item deserialize(const std::string& data);
    
    // Operators
    bool operator==(const Item& other) const;
    bool operator<(const Item& other) const;
};

#endif // ITEM_H

