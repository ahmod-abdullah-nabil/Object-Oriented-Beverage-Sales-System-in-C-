#include "Drink.h"
#include <iomanip>

// Default constructor
Drink::Drink() : name(""), id(0), price(0.0), size(Size::MEDIUM), type(DrinkType::COFFEE), unitsSold(0) {}

// Parameterized constructor
Drink::Drink(std::string name, int id, double price, Size size, DrinkType type, int unitsSold)
    : name(name), id(id), price(price), size(size), type(type), unitsSold(unitsSold) {}

// Getters
std::string Drink::getName() const {
    return name;
}

int Drink::getId() const {
    return id;
}

double Drink::getPrice() const {
    return price;
}

Size Drink::getSize() const {
    return size;
}

DrinkType Drink::getType() const {
    return type;
}

int Drink::getUnitsSold() const {
    return unitsSold;
}

// Setters
void Drink::setName(const std::string& name) {
    this->name = name;
}

void Drink::setId(int id) {
    this->id = id;
}

void Drink::setPrice(double price) {
    this->price = price;
}

void Drink::setSize(Size size) {
    this->size = size;
}

void Drink::setType(DrinkType type) {
    this->type = type;
}

void Drink::setUnitsSold(int units) {
    this->unitsSold = units;
}

// Business logic methods
double Drink::calculateRevenue() const {
    return price * unitsSold;
}

void Drink::displayInfo() const {
    std::cout << std::left << std::setw(4) << id
              << std::setw(25) << name
              << std::setw(10) << getTypeString()
              << std::setw(8) << getSizeString()
              << "$" << std::setw(6) << std::fixed << std::setprecision(2) << price
              << std::setw(12) << unitsSold
              << "$" << std::setw(8) << calculateRevenue() << std::endl;
}

// Helper functions
std::string Drink::getSizeString() const {
    switch (size) {
        case Size::SMALL:  return "Small";
        case Size::MEDIUM: return "Medium";
        case Size::LARGE:  return "Large";
        default:           return "Unknown";
    }
}

std::string Drink::getTypeString() const {
    switch (type) {
        case DrinkType::COFFEE:   return "Coffee";
        case DrinkType::TEA:      return "Tea";
        case DrinkType::JUICE:    return "Juice";
        case DrinkType::SMOOTHIE: return "Smoothie";
        case DrinkType::SODA:     return "Soda";
        default:                  return "Unknown";
    }
}
