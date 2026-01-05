// Step 7: Main Program with Menu System
// File: main.cpp

#include "FoodItem.h"
#include "FoodDatabase.h"
#include "MealPlan.h"
#include "DailyLog.h"
#include "FoodRecommender.h"
#include "DietPlannerSystem.h"
#include <iostream>
#include <cstdlib>

using namespace std;

void displayMainMenu() {
    cout << "\n╔════════════════════════════════════════════╗" << endl;
    cout << "║    DIET PLANNER & CALORIE COUNTER          ║" << endl;
    cout << "╚════════════════════════════════════════════╝" << endl;
    cout << "\n1.  Add Custom Food to Database" << endl;
    cout << "2.  Search Food in Database" << endl;
    cout << "3.  View All Foods" << endl;
    cout << "4.  Add Food to Today's Meal" << endl;
    cout << "5.  View Current Day Plan" << endl;
    cout << "6.  Get Food Recommendations" << endl;
    cout << "7.  Save Day & Start New Day" << endl;
    cout << "8.  View Log History" << endl;
    cout << "9.  View Statistics" << endl;
    cout << "10. Set Daily Calorie Goal" << endl;
    cout << "0.  Exit" << endl;
    cout << "\nEnter your choice: ";
}

void clearScreen() {
    #ifdef _WIN32
        system("cls");
    #else
        system("clear");
    #endif
}

void pressEnterToContinue() {
    cout << "\nPress Enter to continue...";
    cin.ignore();
    cin.get();
}

int main() {
    double calorieGoal;
    
    cout << "╔════════════════════════════════════════════╗" << endl;
    cout << "║  WELCOME TO DIET PLANNER & CALORIE COUNTER ║" << endl;
    cout << "╚════════════════════════════════════════════╝" << endl;
    
    cout << "\nEnter your daily calorie goal (e.g., 2000): ";
    cin >> calorieGoal;
    
    DietPlannerSystem system(calorieGoal);
    
    int choice;
    bool running = true;

    while (running) {
        displayMainMenu();
        cin >> choice;

        switch (choice) {
            case 1:
                clearScreen();
                system.addCustomFood();
                pressEnterToContinue();
                break;

            case 2:
                clearScreen();
                system.searchFood();
                pressEnterToContinue();
                break;

            case 3:
                clearScreen();
                system.viewAllFoods();
                pressEnterToContinue();
                break;

            case 4:
                clearScreen();
                system.addFoodToMeal();
                pressEnterToContinue();
                break;

            case 5:
                clearScreen();
                system.viewCurrentDay();
                pressEnterToContinue();
                break;

            case 6:
                clearScreen();
                system.getFoodRecommendations();
                pressEnterToContinue();
                break;

            case 7:
                clearScreen();
                system.saveDayAndStartNew();
                pressEnterToContinue();
                break;

            case 8:
                clearScreen();
                system.viewLogHistory();
                pressEnterToContinue();
                break;

            case 9:
                clearScreen();
                system.displayStatistics();
                pressEnterToContinue();
                break;

            case 10:
                clearScreen();
                system.setCalorieGoal();
                pressEnterToContinue();
                break;

            case 0:
                cout << "\n╔════════════════════════════════════════════╗" << endl;
                cout << "║   Thank you for using Diet Planner!        ║" << endl;
                cout << "║   Stay healthy and eat balanced meals!     ║" << endl;
                cout << "╚════════════════════════════════════════════╝" << endl;
                running = false;
                break;

            default:
                cout << "\n✗ Invalid choice! Please try again." << endl;
                pressEnterToContinue();
                break;
        }

        if (running) {
            clearScreen();
        }
    }

    return 0;
}

/*
COMPILATION INSTRUCTIONS:
========================

For Windows (Using g++):
g++ -o DietPlanner main.cpp -std=c++11

For Linux/Mac:
g++ -o DietPlanner main.cpp -std=c++11

To Run:
./DietPlanner  (Linux/Mac)
DietPlanner.exe (Windows)

FOLDER STRUCTURE:
================
project_folder/
│
├── FoodItem.h
├── FoodDatabase.h
├── MealPlan.h
├── DailyLog.h
├── FoodRecommender.h
├── DietPlannerSystem.h
└── main.cpp

FEATURES IMPLEMENTED:
====================
✓ Hash Table for food database (O(1) search)
✓ Linked List for meal plans
✓ Queue for daily log history
✓ Min-Heap for food recommendations
✓ Sorting algorithms for calorie ranking
✓ User-friendly menu interface
✓ Custom food addition
✓ Calorie tracking and statistics
✓ Meal planning (breakfast, lunch, dinner, snacks)
*/
