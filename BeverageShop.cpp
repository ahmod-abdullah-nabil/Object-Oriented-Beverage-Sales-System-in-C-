#include "BeverageShop.h"
#include <iostream>
#include <iomanip>

// Constructor
BeverageShop::BeverageShop() {
    drinks.reserve(20);
}

// Add a drink to the shop
void BeverageShop::addDrink(const Drink& drink) {
    drinks.push_back(drink);
}

// Initialize 20 drinks with sample data
void BeverageShop::initializeDrinks() {
    // Coffee drinks (IDs 1-8)
    drinks.push_back(Drink("Espresso", 1, 2.99, Size::SMALL, DrinkType::COFFEE, 145));
    drinks.push_back(Drink("Cappuccino", 2, 3.99, Size::MEDIUM, DrinkType::COFFEE, 198));
    drinks.push_back(Drink("Latte", 3, 4.49, Size::LARGE, DrinkType::COFFEE, 223));
    drinks.push_back(Drink("Americano", 4, 3.49, Size::MEDIUM, DrinkType::COFFEE, 167));
    drinks.push_back(Drink("Mocha", 5, 4.99, Size::LARGE, DrinkType::COFFEE, 189));
    drinks.push_back(Drink("Flat White", 6, 4.29, Size::MEDIUM, DrinkType::COFFEE, 134));
    drinks.push_back(Drink("Macchiato", 7, 3.79, Size::SMALL, DrinkType::COFFEE, 156));
    drinks.push_back(Drink("Iced Coffee", 8, 3.99, Size::LARGE, DrinkType::COFFEE, 201));

    // Tea drinks (IDs 9-12)
    drinks.push_back(Drink("Green Tea", 9, 2.49, Size::MEDIUM, DrinkType::TEA, 112));
    drinks.push_back(Drink("Black Tea", 10, 2.49, Size::MEDIUM, DrinkType::TEA, 98));
    drinks.push_back(Drink("Chai Latte", 11, 3.99, Size::LARGE, DrinkType::TEA, 143));
    drinks.push_back(Drink("Iced Tea", 12, 2.99, Size::LARGE, DrinkType::TEA, 176));

    // Juice drinks (IDs 13-16)
    drinks.push_back(Drink("Orange Juice", 13, 3.49, Size::MEDIUM, DrinkType::JUICE, 87));
    drinks.push_back(Drink("Apple Juice", 14, 3.49, Size::MEDIUM, DrinkType::JUICE, 76));
    drinks.push_back(Drink("Mango Juice", 15, 3.99, Size::LARGE, DrinkType::JUICE, 94));
    drinks.push_back(Drink("Berry Blend", 16, 4.29, Size::LARGE, DrinkType::JUICE, 68));

    // Smoothie drinks (IDs 17-19)
    drinks.push_back(Drink("Strawberry Smoothie", 17, 5.49, Size::LARGE, DrinkType::SMOOTHIE, 122));
    drinks.push_back(Drink("Tropical Smoothie", 18, 5.99, Size::LARGE, DrinkType::SMOOTHIE, 108));
    drinks.push_back(Drink("Protein Smoothie", 19, 6.49, Size::LARGE, DrinkType::SMOOTHIE, 91));

    // Soda drink (ID 20)
    drinks.push_back(Drink("Cola", 20, 1.99, Size::MEDIUM, DrinkType::SODA, 203));
}

// Display all drinks in a formatted table
void BeverageShop::displayAllDrinks() const {
    std::cout << "\n" << std::string(85, '=') << std::endl;
    std::cout << "                    BEVERAGE SHOP - ALL DRINKS INVENTORY" << std::endl;
    std::cout << std::string(85, '=') << std::endl;
    std::cout << std::left << std::setw(4) << "ID"
              << std::setw(25) << "Name"
              << std::setw(10) << "Type"
              << std::setw(8) << "Size"
              << std::setw(7) << "Price"
              << std::setw(12) << "Units Sold"
              << std::setw(9) << "Revenue" << std::endl;
    std::cout << std::string(85, '-') << std::endl;

    for (const auto& drink : drinks) {
        drink.displayInfo();
    }
    std::cout << std::string(85, '=') << std::endl;
}

// Find the best-selling coffee
Drink* BeverageShop::findBestSellingCoffee() {
    Drink* bestSelling = nullptr;
    int maxSales = 0;

    for (auto& drink : drinks) {
        if (drink.getType() == DrinkType::COFFEE && drink.getUnitsSold() > maxSales) {
            maxSales = drink.getUnitsSold();
            bestSelling = &drink;
        }
    }

    return bestSelling;
}

// Calculate total revenue from all drinks
double BeverageShop::calculateTotalRevenue() const {
    double totalRevenue = 0.0;
    for (const auto& drink : drinks) {
        totalRevenue += drink.calculateRevenue();
    }
    return totalRevenue;
}

// Display shop statistics
void BeverageShop::displayStatistics() {
    std::cout << "\n" << std::string(85, '=') << std::endl;
    std::cout << "                    BEVERAGE SHOP - STATISTICS" << std::endl;
    std::cout << std::string(85, '=') << std::endl;

    // Best-selling coffee
    Drink* bestCoffee = findBestSellingCoffee();
    if (bestCoffee != nullptr) {
        std::cout << "\n>>> BEST-SELLING COFFEE <<<" << std::endl;
        std::cout << std::string(85, '-') << std::endl;
        std::cout << "  Name:        " << bestCoffee->getName() << std::endl;
        std::cout << "  ID:          " << bestCoffee->getId() << std::endl;
        std::cout << "  Size:        " << bestCoffee->getSizeString() << std::endl;
        std::cout << "  Price:       $" << std::fixed << std::setprecision(2) << bestCoffee->getPrice() << std::endl;
        std::cout << "  Units Sold:  " << bestCoffee->getUnitsSold() << std::endl;
        std::cout << "  Revenue:     $" << std::fixed << std::setprecision(2) << bestCoffee->calculateRevenue() << std::endl;
    } else {
        std::cout << "\nNo coffee drinks found in inventory." << std::endl;
    }

    // Total revenue
    double totalRevenue = calculateTotalRevenue();
    std::cout << "\n>>> TOTAL SHOP REVENUE <<<" << std::endl;
    std::cout << std::string(85, '-') << std::endl;
    std::cout << "  Total Revenue from All Drinks: $" << std::fixed << std::setprecision(2) << totalRevenue << std::endl;

    // Additional statistics
    int totalUnitsSold = 0;
    for (const auto& drink : drinks) {
        totalUnitsSold += drink.getUnitsSold();
    }
    std::cout << "  Total Units Sold:              " << totalUnitsSold << std::endl;
    std::cout << "  Average Revenue per Drink:     $" << std::fixed << std::setprecision(2) 
              << (drinks.size() > 0 ? totalRevenue / drinks.size() : 0) << std::endl;
    std::cout << "  Total Drink Types:             " << drinks.size() << std::endl;

    std::cout << std::string(85, '=') << std::endl;
}
