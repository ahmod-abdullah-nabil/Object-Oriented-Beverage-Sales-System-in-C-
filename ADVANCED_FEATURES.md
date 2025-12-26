# Advanced Enhancements & Alternative Approaches

## ?? Potential Enhancements

### 1. Inheritance Hierarchy

Extend the system with inheritance:

```cpp
// Base class
class Drink {
protected:
    std::string name;
    int id;
    double price;
    Size size;
    int unitsSold;

public:
    virtual void displayInfo() const;
    virtual double calculateRevenue() const;
    virtual ~Drink() = default;
};

// Derived classes
class HotDrink : public Drink {
private:
    int servingTemperature;

public:
    HotDrink(std::string name, int id, double price, Size size, 
             int unitsSold, int temp);
    void displayInfo() const override;
};

class ColdDrink : public Drink {
private:
    bool hasIce;
    int icePercentage;

public:
    ColdDrink(std::string name, int id, double price, Size size,
              int unitsSold, bool ice, int icePercent);
    void displayInfo() const override;
};

class SpecialtyDrink : public Drink {
private:
    std::vector<std::string> ingredients;
    std::string description;

public:
    void addIngredient(const std::string& ingredient);
    void displayInfo() const override;
};
```

### 2. Polymorphism with Virtual Functions

```cpp
class BeverageShop {
private:
    std::vector<std::unique_ptr<Drink>> drinks;  // Polymorphic container

public:
    void displayAllDrinks() const {
        for (const auto& drink : drinks) {
            drink->displayInfo();  // Virtual function call
        }
    }
};
```

### 3. Operator Overloading

```cpp
class Drink {
public:
    // Comparison operators for sorting
    bool operator<(const Drink& other) const {
        return unitsSold < other.unitsSold;
    }
    
    bool operator>(const Drink& other) const {
        return unitsSold > other.unitsSold;
    }
    
    // Stream output operator
    friend std::ostream& operator<<(std::ostream& os, const Drink& drink) {
        os << drink.name << " ($" << drink.price << ")";
        return os;
    }
};

// Usage:
Drink latte = shop.getDrinkById(3);
std::cout << latte << std::endl;  // Uses overloaded << operator
```

### 4. Template Functions for Flexibility

```cpp
template<typename T>
class SalesSystem {
private:
    std::vector<T> items;

public:
    void addItem(const T& item) {
        items.push_back(item);
    }
    
    double calculateTotalRevenue() const {
        double total = 0.0;
        for (const auto& item : items) {
            total += item.calculateRevenue();
        }
        return total;
    }
};

// Can now work with any type that has calculateRevenue()
SalesSystem<Drink> drinkSystem;
SalesSystem<Food> foodSystem;  // If you add a Food class later
```

### 5. Exception Handling

```cpp
class InvalidDrinkException : public std::exception {
private:
    std::string message;

public:
    InvalidDrinkException(const std::string& msg) : message(msg) {}
    
    const char* what() const noexcept override {
        return message.c_str();
    }
};

class Drink {
public:
    void setPrice(double price) {
        if (price < 0) {
            throw InvalidDrinkException("Price cannot be negative!");
        }
        this->price = price;
    }
};

// Usage:
try {
    drink.setPrice(-5.0);
} catch (const InvalidDrinkException& e) {
    std::cerr << "Error: " << e.what() << std::endl;
}
```

### 6. File I/O for Persistence

```cpp
#include <fstream>

class BeverageShop {
public:
    void saveToFile(const std::string& filename) const {
        std::ofstream outFile(filename);
        if (!outFile) {
            std::cerr << "Cannot open file for writing!" << std::endl;
            return;
        }
        
        for (const auto& drink : drinks) {
            outFile << drink.getId() << ","
                    << drink.getName() << ","
                    << drink.getPrice() << ","
                    << static_cast<int>(drink.getSize()) << ","
                    << static_cast<int>(drink.getType()) << ","
                    << drink.getUnitsSold() << "\n";
        }
        outFile.close();
    }
    
    void loadFromFile(const std::string& filename) {
        std::ifstream inFile(filename);
        if (!inFile) {
            std::cerr << "Cannot open file for reading!" << std::endl;
            return;
        }
        
        drinks.clear();
        std::string line;
        while (std::getline(inFile, line)) {
            // Parse CSV line and create Drink objects
            // ... parsing logic ...
        }
        inFile.close();
    }
};
```

### 7. Smart Pointers (Modern C++)

```cpp
#include <memory>

class BeverageShop {
private:
    std::vector<std::shared_ptr<Drink>> drinks;

public:
    void addDrink(std::shared_ptr<Drink> drink) {
        drinks.push_back(drink);
    }
    
    std::shared_ptr<Drink> findDrinkById(int id) {
        for (auto& drink : drinks) {
            if (drink->getId() == id) {
                return drink;  // Shared ownership
            }
        }
        return nullptr;
    }
};

// Usage:
auto latte = std::make_shared<Drink>("Latte", 3, 4.49, Size::LARGE, 
                                      DrinkType::COFFEE, 223);
shop.addDrink(latte);
```

### 8. Lambda Functions and Algorithms

```cpp
#include <algorithm>

class BeverageShop {
public:
    void sortByRevenue() {
        std::sort(drinks.begin(), drinks.end(), 
                  [](const Drink& a, const Drink& b) {
                      return a.calculateRevenue() > b.calculateRevenue();
                  });
    }
    
    std::vector<Drink> filterByType(DrinkType type) const {
        std::vector<Drink> filtered;
        std::copy_if(drinks.begin(), drinks.end(), 
                     std::back_inserter(filtered),
                     [type](const Drink& d) { 
                         return d.getType() == type; 
                     });
        return filtered;
    }
    
    Drink* findTopSeller() {
        auto it = std::max_element(drinks.begin(), drinks.end(),
                                    [](const Drink& a, const Drink& b) {
                                        return a.getUnitsSold() < b.getUnitsSold();
                                    });
        return (it != drinks.end()) ? &(*it) : nullptr;
    }
};
```

### 9. Design Patterns

#### Singleton Pattern (One BeverageShop instance)
```cpp
class BeverageShop {
private:
    static BeverageShop* instance;
    std::vector<Drink> drinks;
    
    BeverageShop() {}  // Private constructor

public:
    static BeverageShop* getInstance() {
        if (instance == nullptr) {
            instance = new BeverageShop();
        }
        return instance;
    }
    
    // Delete copy constructor and assignment operator
    BeverageShop(const BeverageShop&) = delete;
    BeverageShop& operator=(const BeverageShop&) = delete;
};

BeverageShop* BeverageShop::instance = nullptr;
```

#### Factory Pattern (Create drinks dynamically)
```cpp
class DrinkFactory {
public:
    static std::unique_ptr<Drink> createDrink(const std::string& type,
                                               const std::string& name,
                                               int id, double price,
                                               Size size, int unitsSold) {
        if (type == "coffee") {
            return std::make_unique<CoffeeDrink>(name, id, price, size, unitsSold);
        } else if (type == "tea") {
            return std::make_unique<TeaDrink>(name, id, price, size, unitsSold);
        }
        // ... other types ...
        return nullptr;
    }
};
```

#### Observer Pattern (Notify when stock changes)
```cpp
class Observer {
public:
    virtual void update(const Drink& drink) = 0;
    virtual ~Observer() = default;
};

class StockAlert : public Observer {
public:
    void update(const Drink& drink) override {
        if (drink.getUnitsSold() > 200) {
            std::cout << "Alert: " << drink.getName() 
                      << " is very popular! Consider restocking." << std::endl;
        }
    }
};

class Drink {
private:
    std::vector<Observer*> observers;

public:
    void addObserver(Observer* obs) {
        observers.push_back(obs);
    }
    
    void notifyObservers() {
        for (auto* obs : observers) {
            obs->update(*this);
        }
    }
    
    void setUnitsSold(int units) {
        unitsSold = units;
        notifyObservers();
    }
};
```

### 10. Menu-Driven Interface

```cpp
class BeverageShop {
public:
    void displayMenu() {
        int choice;
        do {
            std::cout << "\n=== BEVERAGE SHOP MENU ===" << std::endl;
            std::cout << "1. Display all drinks" << std::endl;
            std::cout << "2. Find best-selling coffee" << std::endl;
            std::cout << "3. Calculate total revenue" << std::endl;
            std::cout << "4. Add new drink" << std::endl;
            std::cout << "5. Search drink by name" << std::endl;
            std::cout << "6. Update drink sales" << std::endl;
            std::cout << "7. Save to file" << std::endl;
            std::cout << "8. Load from file" << std::endl;
            std::cout << "0. Exit" << std::endl;
            std::cout << "Enter choice: ";
            std::cin >> choice;
            
            switch (choice) {
                case 1: displayAllDrinks(); break;
                case 2: showBestSellingCoffee(); break;
                case 3: showTotalRevenue(); break;
                case 4: addNewDrink(); break;
                case 5: searchDrink(); break;
                case 6: updateSales(); break;
                case 7: saveToFile("drinks.csv"); break;
                case 8: loadFromFile("drinks.csv"); break;
                case 0: std::cout << "Goodbye!" << std::endl; break;
                default: std::cout << "Invalid choice!" << std::endl;
            }
        } while (choice != 0);
    }
};
```

### 11. Statistics and Analytics

```cpp
class BeverageShop {
public:
    struct Statistics {
        double totalRevenue;
        int totalUnitsSold;
        double averagePrice;
        Drink* topSeller;
        std::map<DrinkType, double> revenueByType;
        std::map<Size, int> salesBySize;
    };
    
    Statistics getStatistics() const {
        Statistics stats;
        stats.totalRevenue = calculateTotalRevenue();
        stats.totalUnitsSold = 0;
        double totalPrice = 0.0;
        
        for (const auto& drink : drinks) {
            stats.totalUnitsSold += drink.getUnitsSold();
            totalPrice += drink.getPrice();
            
            // Revenue by type
            stats.revenueByType[drink.getType()] += drink.calculateRevenue();
            
            // Sales by size
            stats.salesBySize[drink.getSize()] += drink.getUnitsSold();
        }
        
        stats.averagePrice = totalPrice / drinks.size();
        return stats;
    }
    
    void displayDetailedAnalytics() {
        auto stats = getStatistics();
        
        std::cout << "\n=== DETAILED ANALYTICS ===" << std::endl;
        std::cout << "Total Revenue: $" << stats.totalRevenue << std::endl;
        std::cout << "Total Units Sold: " << stats.totalUnitsSold << std::endl;
        
        std::cout << "\nRevenue by Type:" << std::endl;
        for (const auto& pair : stats.revenueByType) {
            std::cout << "  " << getTypeString(pair.first) 
                      << ": $" << pair.second << std::endl;
        }
        
        std::cout << "\nSales by Size:" << std::endl;
        for (const auto& pair : stats.salesBySize) {
            std::cout << "  " << getSizeString(pair.first) 
                      << ": " << pair.second << " units" << std::endl;
        }
    }
};
```

### 12. Date/Time Tracking

```cpp
#include <ctime>
#include <chrono>

class Sale {
private:
    int saleId;
    Drink drink;
    std::chrono::system_clock::time_point timestamp;
    int quantity;

public:
    Sale(int id, const Drink& d, int qty)
        : saleId(id), drink(d), quantity(qty),
          timestamp(std::chrono::system_clock::now()) {}
    
    std::string getFormattedTime() const {
        auto time = std::chrono::system_clock::to_time_t(timestamp);
        return std::ctime(&time);
    }
};

class BeverageShop {
private:
    std::vector<Sale> salesHistory;

public:
    void recordSale(const Drink& drink, int quantity) {
        salesHistory.emplace_back(salesHistory.size() + 1, drink, quantity);
    }
    
    void displaySalesHistory() const {
        for (const auto& sale : salesHistory) {
            std::cout << "Sale #" << sale.getSaleId() 
                      << " - " << sale.getDrink().getName()
                      << " x" << sale.getQuantity()
                      << " at " << sale.getFormattedTime() << std::endl;
        }
    }
};
```

## ?? Performance Optimizations

### 1. Move Semantics (C++11)
```cpp
class Drink {
public:
    // Move constructor
    Drink(Drink&& other) noexcept
        : name(std::move(other.name)),
          id(other.id),
          price(other.price) {
        // Transfer ownership instead of copying
    }
    
    // Move assignment operator
    Drink& operator=(Drink&& other) noexcept {
        if (this != &other) {
            name = std::move(other.name);
            id = other.id;
            price = other.price;
        }
        return *this;
    }
};
```

### 2. Reserve Vector Capacity
```cpp
BeverageShop::BeverageShop() {
    drinks.reserve(100);  // Pre-allocate memory for 100 drinks
}
```

### 3. Use emplace_back Instead of push_back
```cpp
// More efficient - constructs in place
drinks.emplace_back("Latte", 3, 4.49, Size::LARGE, DrinkType::COFFEE, 223);

// Less efficient - creates temporary then copies
drinks.push_back(Drink("Latte", 3, 4.49, Size::LARGE, DrinkType::COFFEE, 223));
```

## ?? Testing Framework

```cpp
#include <cassert>

void testDrinkClass() {
    Drink drink("Test", 1, 5.0, Size::MEDIUM, DrinkType::COFFEE, 10);
    
    assert(drink.getName() == "Test");
    assert(drink.getPrice() == 5.0);
    assert(drink.calculateRevenue() == 50.0);
    
    std::cout << "All Drink tests passed!" << std::endl;
}

void testBeverageShop() {
    BeverageShop shop;
    shop.initializeDrinks();
    
    assert(shop.getDrinkCount() == 20);
    assert(shop.calculateTotalRevenue() > 0);
    
    std::cout << "All BeverageShop tests passed!" << std::endl;
}

int main() {
    testDrinkClass();
    testBeverageShop();
    return 0;
}
```

## ?? Summary

This document shows how you can extend the basic OOP project to include:
- Advanced OOP concepts (inheritance, polymorphism)
- Modern C++ features (smart pointers, lambdas, move semantics)
- Design patterns (Singleton, Factory, Observer)
- File I/O and persistence
- Enhanced user interface
- Statistics and analytics
- Performance optimizations
- Testing frameworks

Start with the basic implementation and gradually add these features as you become more comfortable with C++ and OOP principles!
