# Object-Oriented Beverage Sales System in C++

A comprehensive beverage sales management system demonstrating Object-Oriented Programming (OOP) principles in C++.

## ?? Project Overview

This project implements a beverage shop management system that:
- Manages an inventory of 20 different drinks
- Tracks sales data and calculates revenue
- Identifies best-selling products
- Demonstrates core OOP concepts: Encapsulation, Abstraction, and Data Hiding

## ?? Features

- **Drink Management**: Store and manage information about various beverages
- **Sales Tracking**: Track units sold for each drink
- **Revenue Calculation**: Automatically calculate revenue per drink and total shop revenue
- **Best Seller Analysis**: Identify the best-selling coffee drink
- **Formatted Output**: Clean, table-formatted display of all drinks and statistics

## ??? Project Structure

```
??? Drink.h              # Drink class header file
??? Drink.cpp            # Drink class implementation
??? BeverageShop.h       # BeverageShop class header file
??? BeverageShop.cpp     # BeverageShop class implementation
??? main.cpp             # Main program entry point
??? README.md            # Project documentation
```

## ?? Class Design

### Drink Class
The core class representing a beverage item.

**Attributes:**
- `name` (string): Name of the drink
- `id` (int): Unique identifier
- `price` (double): Price per unit
- `size` (Size enum): Small, Medium, or Large
- `type` (DrinkType enum): Coffee, Tea, Juice, Smoothie, or Soda
- `unitsSold` (int): Number of units sold

**Methods:**
- Getters and Setters for all attributes
- `calculateRevenue()`: Calculate total revenue for this drink
- `displayInfo()`: Display drink information in formatted output
- Helper methods for string conversion

### BeverageShop Class
Manages the collection of drinks and provides business logic.

**Methods:**
- `initializeDrinks()`: Initialize inventory with 20 sample drinks
- `displayAllDrinks()`: Display all drinks in a formatted table
- `findBestSellingCoffee()`: Find and return the best-selling coffee
- `calculateTotalRevenue()`: Calculate total revenue from all drinks
- `displayStatistics()`: Display comprehensive statistics

## ?? Sample Output

```
====================================================================================
                    BEVERAGE SHOP - ALL DRINKS INVENTORY
====================================================================================
ID  Name                     Type      Size    Price   Units Sold  Revenue
------------------------------------------------------------------------------------
1   Espresso                 Coffee    Small   $2.99   145         $433.55
2   Cappuccino               Coffee    Medium  $3.99   198         $790.02
3   Latte                    Coffee    Large   $4.49   223         $1001.27
...
====================================================================================

====================================================================================
                    BEVERAGE SHOP - STATISTICS
====================================================================================

>>> BEST-SELLING COFFEE <<<
------------------------------------------------------------------------------------
  Name:        Latte
  ID:          3
  Size:        Large
  Price:       $4.49
  Units Sold:  223
  Revenue:     $1001.27

>>> TOTAL SHOP REVENUE <<<
------------------------------------------------------------------------------------
  Total Revenue from All Drinks: $12,345.67
  Total Units Sold:              2,891
  Average Revenue per Drink:     $617.28
  Total Drink Types:             20
====================================================================================
```

## ?? How to Compile and Run

### Using g++:
```bash
g++ -std=c++11 main.cpp Drink.cpp BeverageShop.cpp -o beverage_system
./beverage_system
```

### Using Visual Studio:
1. Open Visual Studio
2. Create a new C++ Console Application
3. Add all .cpp and .h files to the project
4. Build and run (Ctrl+F5)

### Using CMake:
```bash
mkdir build
cd build
cmake ..
make
./beverage_system
```

## ?? OOP Concepts Demonstrated

### 1. Encapsulation
- Private data members with public getter/setter methods
- Data protection from unauthorized access

### 2. Abstraction
- Hide complex implementation details
- Expose only necessary interfaces through public methods

### 3. Class Design
- Well-defined classes with clear responsibilities
- Drink class for individual items
- BeverageShop class for business logic

### 4. Data Hiding
- Private attributes accessible only through public methods
- Controlled access to object state

### 5. Enumerations
- Type-safe enums for Size and DrinkType
- Better code readability and type safety

## ?? Inventory Details

The system includes 20 drinks across 5 categories:
- **8 Coffee drinks**: Espresso, Cappuccino, Latte, Americano, Mocha, Flat White, Macchiato, Iced Coffee
- **4 Tea drinks**: Green Tea, Black Tea, Chai Latte, Iced Tea
- **4 Juice drinks**: Orange Juice, Apple Juice, Mango Juice, Berry Blend
- **3 Smoothies**: Strawberry Smoothie, Tropical Smoothie, Protein Smoothie
- **1 Soda**: Cola

## ?? Learning Outcomes

This project helps you learn:
- How to design and implement classes in C++
- Proper use of constructors and member functions
- Encapsulation and data hiding principles
- Working with vectors and dynamic arrays
- Enumerations and type safety
- Formatted console output
- Business logic implementation

## ?? Future Enhancements

Potential improvements:
- Add inheritance (e.g., HotDrink, ColdDrink classes)
- Implement polymorphism with virtual functions
- Add file I/O for persistent storage
- Create a menu-driven interface
- Add date/time tracking for sales
- Implement sorting and filtering options
- Add customer class and order management

## ?? Requirements Met

? Learn class concepts in C++  
? Use OOP to define Drink class  
? Create array of 20 drinks with complete information  
? Output best-selling coffee information  
? Calculate and display total sales revenue  

## ????? Author

Created as a demonstration of Object-Oriented Programming principles in C++.

## ?? License

This project is open source and available for educational purposes.
