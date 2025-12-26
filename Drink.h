#ifndef DRINK_H
#define DRINK_H

#include <string>
#include <iostream>

// Enum for drink sizes
enum class Size {
    SMALL,
    MEDIUM,
    LARGE
};

// Enum for drink types
enum class DrinkType {
    COFFEE,
    TEA,
    JUICE,
    SMOOTHIE,
    SODA
};

class Drink {
private:
    std::string name;
    int id;
    double price;
    Size size;
    DrinkType type;
    int unitsSold;

public:
    // Constructors
    Drink();
    Drink(std::string name, int id, double price, Size size, DrinkType type, int unitsSold);

    // Getters
    std::string getName() const;
    int getId() const;
    double getPrice() const;
    Size getSize() const;
    DrinkType getType() const;
    int getUnitsSold() const;

    // Setters
    void setName(const std::string& name);
    void setId(int id);
    void setPrice(double price);
    void setSize(Size size);
    void setType(DrinkType type);
    void setUnitsSold(int units);

    // Business logic methods
    double calculateRevenue() const;
    void displayInfo() const;

    // Helper functions
    std::string getSizeString() const;
    std::string getTypeString() const;
};

#endif // DRINK_H
