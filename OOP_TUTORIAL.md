# C++ OOP Tutorial: Understanding the Beverage Sales System

## ?? Introduction to Object-Oriented Programming in C++

This document provides a detailed explanation of the OOP concepts used in the Beverage Sales System.

## ?? Core OOP Concepts

### 1. Classes and Objects

**What is a Class?**
A class is a blueprint or template for creating objects. It defines the properties (attributes) and behaviors (methods) that objects of that class will have.

**What is an Object?**
An object is an instance of a class. When you create an object, you allocate memory for that specific instance.

```cpp
// Class definition
class Drink {
    // Class members
};

// Object creation
Drink myDrink;  // 'myDrink' is an object of class 'Drink'
```

### 2. Encapsulation

Encapsulation is the bundling of data (attributes) and methods that operate on that data within a single unit (class). It also restricts direct access to some of the object's components.

**Benefits:**
- Protects data from unauthorized access
- Makes code more maintainable
- Allows internal implementation to change without affecting external code

**Example from our project:**
```cpp
class Drink {
private:
    std::string name;  // Private - cannot be accessed directly
    double price;      // Private - cannot be accessed directly

public:
    // Public methods to access private data
    std::string getName() const { return name; }
    void setName(const std::string& name) { this->name = name; }
};
```

### 3. Access Specifiers

C++ provides three access specifiers:

- **private**: Members are accessible only within the class
- **public**: Members are accessible from anywhere
- **protected**: Members are accessible in the class and derived classes

```cpp
class Drink {
private:
    int id;           // Only accessible within Drink class

public:
    void displayInfo();  // Accessible from anywhere

protected:
    // Would be accessible in derived classes (not used in this project)
};
```

### 4. Constructors

Constructors are special member functions that initialize objects when they are created.

**Default Constructor:**
```cpp
Drink::Drink() 
    : name(""), id(0), price(0.0), size(Size::MEDIUM), 
      type(DrinkType::COFFEE), unitsSold(0) 
{
    // Initializes all members to default values
}
```

**Parameterized Constructor:**
```cpp
Drink::Drink(std::string name, int id, double price, Size size, 
             DrinkType type, int unitsSold)
    : name(name), id(id), price(price), size(size), 
      type(type), unitsSold(unitsSold) 
{
    // Initializes members with provided values
}
```

### 5. Getters and Setters

**Getters** retrieve private data, **Setters** modify private data.

```cpp
// Getter - returns value without modifying it
std::string Drink::getName() const {
    return name;
}

// Setter - modifies private data with validation possible
void Drink::setPrice(double price) {
    // Could add validation here
    if (price >= 0) {
        this->price = price;
    }
}
```

**Why use const in getters?**
The `const` keyword indicates that this method doesn't modify the object's state.

### 6. Member Functions

Member functions are functions defined inside a class that operate on the class's data.

```cpp
// Declared in header file
class Drink {
public:
    double calculateRevenue() const;
};

// Defined in implementation file
double Drink::calculateRevenue() const {
    return price * unitsSold;  // Uses private members
}
```

### 7. Enumerations (enum class)

Enumerations define a set of named constants, making code more readable and type-safe.

```cpp
enum class Size {
    SMALL,
    MEDIUM,
    LARGE
};

enum class DrinkType {
    COFFEE,
    TEA,
    JUICE,
    SMOOTHIE,
    SODA
};

// Usage
Size mySize = Size::LARGE;
DrinkType myType = DrinkType::COFFEE;
```

**Benefits of enum class:**
- Type safety (cannot accidentally mix different enum types)
- No implicit conversion to int
- Scoped names (Size::LARGE vs just LARGE)

### 8. The `this` Pointer

The `this` pointer is an implicit parameter to all member functions that points to the object for which the function is called.

```cpp
void Drink::setName(const std::string& name) {
    this->name = name;  // 'this->name' is the member, 'name' is the parameter
}
```

## ??? Class Design Principles

### Single Responsibility Principle

Each class should have one primary responsibility:

- **Drink class**: Represents a single beverage item
- **BeverageShop class**: Manages the collection and business logic

### Separation of Interface and Implementation

**Header File (.h)**: Declares the class interface
```cpp
// Drink.h
class Drink {
public:
    std::string getName() const;  // Declaration only
};
```

**Implementation File (.cpp)**: Defines the actual implementation
```cpp
// Drink.cpp
std::string Drink::getName() const {
    return name;  // Implementation
}
```

## ?? Understanding Specific Features

### 1. Vector Container

Vectors are dynamic arrays that can grow or shrink in size.

```cpp
#include <vector>

class BeverageShop {
private:
    std::vector<Drink> drinks;  // Dynamic array of Drink objects

public:
    void addDrink(const Drink& drink) {
        drinks.push_back(drink);  // Add to end of vector
    }
};
```

**Benefits:**
- Automatic memory management
- Dynamic sizing
- Easy iteration

### 2. Const Correctness

Using `const` properly makes code safer and more understandable.

```cpp
// This function promises not to modify the object
double Drink::calculateRevenue() const {
    return price * unitsSold;
}

// Pass by const reference - efficient and safe
void BeverageShop::addDrink(const Drink& drink) {
    drinks.push_back(drink);
}
```

### 3. Reference Variables

References provide an alias to an existing variable without copying.

```cpp
// Pass by value (makes a copy - inefficient for large objects)
void addDrink(Drink drink) { }

// Pass by reference (no copy - efficient)
void addDrink(Drink& drink) { }

// Pass by const reference (no copy, cannot modify - best for reading)
void addDrink(const Drink& drink) { }
```

### 4. Range-based For Loop

Modern C++ way to iterate through containers.

```cpp
for (const auto& drink : drinks) {
    // 'auto' automatically deduces type (Drink in this case)
    // 'const&' means we're not copying and not modifying
    drink.displayInfo();
}
```

## ?? Step-by-Step Code Walkthrough

### Creating and Using Objects

```cpp
// 1. Create a BeverageShop object
BeverageShop shop;

// 2. Initialize drinks (calls initializeDrinks method)
shop.initializeDrinks();

// 3. Behind the scenes, this creates 20 Drink objects:
drinks.push_back(Drink("Latte", 3, 4.49, Size::LARGE, DrinkType::COFFEE, 223));

// 4. Each Drink object is initialized with the parameterized constructor
```

### Finding Best-Selling Coffee

```cpp
Drink* BeverageShop::findBestSellingCoffee() {
    Drink* bestSelling = nullptr;  // Pointer to store result
    int maxSales = 0;

    // Iterate through all drinks
    for (auto& drink : drinks) {
        // Check if it's coffee AND has more sales than current max
        if (drink.getType() == DrinkType::COFFEE && 
            drink.getUnitsSold() > maxSales) {
            maxSales = drink.getUnitsSold();
            bestSelling = &drink;  // Store address of this drink
        }
    }

    return bestSelling;  // Return pointer to best-selling coffee
}
```

### Calculating Revenue

```cpp
double BeverageShop::calculateTotalRevenue() const {
    double totalRevenue = 0.0;
    
    // Sum up revenue from each drink
    for (const auto& drink : drinks) {
        totalRevenue += drink.calculateRevenue();
    }
    
    return totalRevenue;
}
```

## ?? Learning Exercises

### Exercise 1: Add a New Attribute
Add a `calories` attribute to the Drink class:
1. Add private member: `int calories;`
2. Update constructors
3. Add getter and setter
4. Display in output

### Exercise 2: Add a Discount Feature
Add a discount percentage to drinks:
1. Add `double discount;` (0-100%)
2. Modify `calculateRevenue()` to apply discount
3. Add method to set discount

### Exercise 3: Implement Search
Add a method to search drinks by name:
```cpp
Drink* BeverageShop::findDrinkByName(const std::string& name);
```

### Exercise 4: Add Inheritance
Create derived classes:
```cpp
class HotDrink : public Drink {
private:
    int temperature;
public:
    // Add specific methods
};

class ColdDrink : public Drink {
private:
    bool hasIce;
public:
    // Add specific methods
};
```

## ?? Memory Management

### Stack vs Heap

**Stack Allocation (Automatic):**
```cpp
Drink myDrink;  // Allocated on stack, automatically destroyed
```

**Heap Allocation (Dynamic):**
```cpp
Drink* myDrink = new Drink();  // Allocated on heap
// ... use myDrink ...
delete myDrink;  // Must manually delete
```

**Smart Pointers (Modern C++):**
```cpp
#include <memory>
std::unique_ptr<Drink> myDrink = std::make_unique<Drink>();
// Automatically deleted when out of scope
```

## ?? Compilation Process

### Separate Compilation

```
1. Preprocessing: Handle #include, #define directives
   g++ -E Drink.cpp > Drink.i

2. Compilation: Convert to assembly
   g++ -S Drink.cpp > Drink.s

3. Assembly: Convert to machine code
   g++ -c Drink.cpp ? Drink.o

4. Linking: Combine all object files
   g++ main.o Drink.o BeverageShop.o -o program
```

### Header Guards

Prevent multiple inclusion of the same header:
```cpp
#ifndef DRINK_H
#define DRINK_H

// Header content

#endif // DRINK_H
```

## ?? Best Practices Demonstrated

1. **Use meaningful names**: `calculateRevenue()` not `calcRev()`
2. **Const correctness**: Mark methods that don't modify state as `const`
3. **Pass by const reference**: For efficiency with large objects
4. **Initialize in constructor**: Use member initializer lists
5. **Encapsulation**: Keep data private, provide public interface
6. **DRY principle**: Don't Repeat Yourself - use methods
7. **Comments**: Explain why, not what (code should be self-explanatory)
8. **Header guards**: Prevent multiple inclusion
9. **Separation of concerns**: Interface (.h) and implementation (.cpp)
10. **Type safety**: Use enum class instead of plain int

## ?? Additional Resources

- C++ Reference: https://en.cppreference.com/
- Learn C++: https://www.learncpp.com/
- C++ Core Guidelines: https://isocpp.github.io/CppCoreGuidelines/

## ?? Key Takeaways

1. **Classes** are blueprints for creating objects
2. **Encapsulation** protects data and provides controlled access
3. **Constructors** initialize objects properly
4. **Member functions** operate on class data
5. **Const correctness** makes code safer and more maintainable
6. **Vectors** provide dynamic arrays with automatic memory management
7. **Enumerations** improve code readability and type safety
8. **Separation** of interface and implementation improves maintainability

## ?? Debugging Tips

1. **Print statements**: Use `std::cout` to track values
2. **Check return values**: Especially for pointers (nullptr check)
3. **Validate input**: Check ranges and valid values
4. **Use debugger**: Step through code line by line
5. **Compiler warnings**: Always compile with `-Wall` flag

```bash
g++ -std=c++11 -Wall -Wextra main.cpp Drink.cpp BeverageShop.cpp -o program
```

Happy coding! ??
