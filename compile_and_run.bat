@echo off
echo ============================================
echo  Compiling Beverage Sales System...
echo ============================================
echo.

g++ -std=c++11 main.cpp Drink.cpp BeverageShop.cpp -o beverage_system.exe

if %errorlevel% equ 0 (
    echo.
    echo ============================================
    echo  Compilation successful!
    echo  Executable: beverage_system.exe
    echo ============================================
    echo.
    echo Running the program...
    echo.
    beverage_system.exe
) else (
    echo.
    echo ============================================
    echo  Compilation failed!
    echo ============================================
    pause
)
