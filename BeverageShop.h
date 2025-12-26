#ifndef BEVERAGE_SHOP_H
#define BEVERAGE_SHOP_H

#include "Drink.h"
#include <vector>

class BeverageShop {
private:
    std::vector<Drink> drinks;

public:
    // Constructor
    BeverageShop();

    // Methods
    void addDrink(const Drink& drink);
    void initializeDrinks();
    void displayAllDrinks() const;
    Drink* findBestSellingCoffee();
    double calculateTotalRevenue() const;
    void displayStatistics();
};

#endif // BEVERAGE_SHOP_H
