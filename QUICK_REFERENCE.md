# Quick Reference Guide

## ?? Quick Start

### Compile and Run
```bash
# Using g++
g++ -std=c++11 main.cpp Drink.cpp BeverageShop.cpp -o beverage_system
./beverage_system

# Using the batch file (Windows)
compile_and_run.bat

# Using CMake
mkdir build && cd build
cmake ..
make
./beverage_system
```

## ?? File Structure

```
Project Root/
??? Drink.h                    # Drink class declaration
??? Drink.cpp                  # Drink class implementation
??? BeverageShop.h             # BeverageShop class declaration
??? BeverageShop.cpp           # BeverageShop class implementation
??? main.cpp                   # Program entry point
??? CMakeLists.txt             # CMake build configuration
??? compile_and_run.bat        # Windows compilation script
??? README.md                  # Project documentation
??? OOP_TUTORIAL.md           # Detailed OOP tutorial
??? ADVANCED_FEATURES.md      # Advanced enhancements guide
??? QUICK_REFERENCE.md        # This file
```

## ?? Core Classes

### Drink Class
```cpp
// Create a drink
Drink latte("Latte", 3, 4.49, Size::LARGE, DrinkType::COFFEE, 223);

// Use getters
std::string name = latte.getName();
double price = latte.getPrice();
int sales = latte.getUnitsSold();

// Use setters
latte.setPrice(4.99);
latte.setUnitsSold(250);

// Calculate revenue
double revenue = latte.calculateRevenue();  // price * unitsSold

// Display information
latte.displayInfo();
```

### BeverageShop Class
```cpp
// Create shop
BeverageShop shop;

// Initialize with 20 drinks
shop.initializeDrinks();

// Display all drinks
shop.displayAllDrinks();

// Find best-selling coffee
Drink* bestCoffee = shop.findBestSellingCoffee();

// Calculate total revenue
double total = shop.calculateTotalRevenue();

// Display statistics
shop.displayStatistics();
```

## ?? Enumerations

### Size Enum
```cpp
enum class Size {
    SMALL,
    MEDIUM,
    LARGE
};

// Usage
Size mySize = Size::LARGE;
```

### DrinkType Enum
```cpp
enum class DrinkType {
    COFFEE,
    TEA,
    JUICE,
    SMOOTHIE,
    SODA
};

// Usage
DrinkType myType = DrinkType::COFFEE;
```

## ?? Sample Drinks in System

### Coffee (8 drinks)
1. Espresso - Small, $2.99, 145 sold
2. Cappuccino - Medium, $3.99, 198 sold
3. **Latte - Large, $4.49, 223 sold** (Best seller!)
4. Americano - Medium, $3.49, 167 sold
5. Mocha - Large, $4.99, 189 sold
6. Flat White - Medium, $4.29, 134 sold
7. Macchiato - Small, $3.79, 156 sold
8. Iced Coffee - Large, $3.99, 201 sold

### Tea (4 drinks)
9. Green Tea - Medium, $2.49, 112 sold
10. Black Tea - Medium, $2.49, 98 sold
11. Chai Latte - Large, $3.99, 143 sold
12. Iced Tea - Large, $2.99, 176 sold

### Juice (4 drinks)
13. Orange Juice - Medium, $3.49, 87 sold
14. Apple Juice - Medium, $3.49, 76 sold
15. Mango Juice - Large, $3.99, 94 sold
16. Berry Blend - Large, $4.29, 68 sold

### Smoothie (3 drinks)
17. Strawberry Smoothie - Large, $5.49, 122 sold
18. Tropical Smoothie - Large, $5.99, 108 sold
19. Protein Smoothie - Large, $6.49, 91 sold

### Soda (1 drink)
20. Cola - Medium, $1.99, 203 sold

## ?? Expected Output

```
Total Revenue: $10,885.49
Total Units Sold: 2,791 units
Best-Selling Coffee: Latte (223 units)
```

## ?? Common Operations

### Adding a New Drink
```cpp
// In BeverageShop.cpp, add to initializeDrinks():
drinks.push_back(Drink("New Drink", 21, 3.99, Size::MEDIUM, 
                       DrinkType::COFFEE, 50));
```

### Modifying Drink Information
```cpp
Drink myDrink;
myDrink.setName("Updated Name");
myDrink.setPrice(5.99);
myDrink.setUnitsSold(100);
```

### Calculating Individual Revenue
```cpp
Drink latte("Latte", 3, 4.49, Size::LARGE, DrinkType::COFFEE, 223);
double revenue = latte.calculateRevenue();  // 4.49 * 223 = $1001.27
```

## ?? Key OOP Concepts Used

### 1. Encapsulation
- Private data members
- Public getter/setter methods
- Controlled access to data

### 2. Abstraction
- Hide implementation details
- Expose clean public interface
- User doesn't need to know internal workings

### 3. Classes & Objects
```cpp
// Class = Blueprint
class Drink { /* ... */ };

// Object = Instance
Drink myDrink;
```

### 4. Constructors
```cpp
// Default constructor
Drink();

// Parameterized constructor
Drink(string name, int id, double price, ...);
```

### 5. Member Functions
```cpp
// Inside class
double calculateRevenue() const;

// Call on object
myDrink.calculateRevenue();
```

## ?? Debugging Tips

### Check Compilation
```bash
g++ -std=c++11 -Wall -Wextra main.cpp Drink.cpp BeverageShop.cpp -o test
```

### Common Errors

**Error: "undefined reference to..."**
- Solution: Make sure all .cpp files are compiled together

**Error: "cannot open source file..."**
- Solution: Check file paths and names

**Error: "no matching function for call to..."**
- Solution: Check constructor parameters match

### Print Debug Info
```cpp
std::cout << "Debug: " << drink.getName() << std::endl;
std::cout << "Revenue: " << drink.calculateRevenue() << std::endl;
```

## ?? Modification Checklist

When adding a new attribute to Drink:
- [ ] Add private member variable in Drink.h
- [ ] Update default constructor in Drink.cpp
- [ ] Update parameterized constructor in Drink.cpp
- [ ] Add getter method (declaration in .h, definition in .cpp)
- [ ] Add setter method (declaration in .h, definition in .cpp)
- [ ] Update displayInfo() if needed
- [ ] Update all Drink object creations in initializeDrinks()

## ?? Testing the Program

### Verify Correct Output
1. Should display 20 drinks in a table
2. Best-selling coffee should be "Latte" with 223 units
3. Total revenue should be $10,885.49
4. Total units sold should be 2,791

### Manual Test Cases
```cpp
// Test 1: Create a drink
Drink test("Test", 1, 5.0, Size::MEDIUM, DrinkType::COFFEE, 10);
assert(test.calculateRevenue() == 50.0);

// Test 2: Find best seller
BeverageShop shop;
shop.initializeDrinks();
Drink* best = shop.findBestSellingCoffee();
assert(best != nullptr);
assert(best->getName() == "Latte");

// Test 3: Calculate total revenue
double total = shop.calculateTotalRevenue();
assert(total > 10000 && total < 11000);
```

## ?? Extension Ideas

1. **Add input validation** in setters
2. **Implement search** by name or ID
3. **Add sorting** by different criteria
4. **Save/load data** from files
5. **Create a menu system** for user interaction
6. **Add discount system** for promotions
7. **Implement inventory** management (stock levels)
8. **Track sales history** with timestamps
9. **Generate reports** (daily, weekly, monthly)
10. **Add customer class** and order management

## ?? Useful Commands

### View file contents
```bash
cat Drink.h          # Linux/Mac
type Drink.h         # Windows
```

### Count lines of code
```bash
wc -l *.cpp *.h      # Linux/Mac
```

### Search for text in files
```bash
grep "calculateRevenue" *.cpp    # Linux/Mac
findstr "calculateRevenue" *.cpp # Windows
```

## ?? Quick Links

- [README.md](README.md) - Project overview
- [OOP_TUTORIAL.md](OOP_TUTORIAL.md) - Detailed OOP concepts
- [ADVANCED_FEATURES.md](ADVANCED_FEATURES.md) - Enhancement ideas

## ? Performance Tips

1. Use `const&` for passing objects to avoid copies
2. Reserve vector capacity if size is known
3. Use `emplace_back()` instead of `push_back()`
4. Mark methods that don't modify state as `const`
5. Use `auto` with range-based for loops

## ?? Success Criteria

Your program works correctly if:
- ? Compiles without errors or warnings
- ? Displays 20 drinks with all information
- ? Correctly identifies best-selling coffee (Latte)
- ? Calculates correct total revenue ($10,885.49)
- ? Shows proper formatting and alignment
- ? Handles edge cases (no drinks, no coffee, etc.)

---

**Pro Tip**: Keep this file open while coding for quick reference!
