#include <iostream>
#include "BeverageShop.h"

using namespace std;

int main() {
    cout << "\n";
    cout << "**************************************************************\n";
    cout << "*                                                            *\n";
    cout << "*       OBJECT-ORIENTED BEVERAGE SALES SYSTEM IN C++         *\n";
    cout << "*                                                            *\n";
    cout << "**************************************************************\n";

    // Create a beverage shop
    BeverageShop shop;

    // Initialize with 20 drinks
    shop.initializeDrinks();

    // Display all drinks
    shop.displayAllDrinks();

    // Display statistics (best-selling coffee and total revenue)
    shop.displayStatistics();

    cout << "\n>>> Press Enter to exit...";
    cin.get();

    return 0;
}
