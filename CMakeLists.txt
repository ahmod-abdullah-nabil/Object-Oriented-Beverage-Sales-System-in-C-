cmake_minimum_required(VERSION 3.10)
project(BeverageSalesSystem)

# Set C++ standard
set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Add executable
add_executable(beverage_system
    main.cpp
    Drink.cpp
    BeverageShop.cpp
)

# Include directories
target_include_directories(beverage_system PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})
