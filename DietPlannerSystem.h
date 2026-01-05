// Step 6: Main System Integration
// File: DietPlannerSystem.h

#ifndef DIETPLANNERSYSTEM_H
#define DIETPLANNERSYSTEM_H

#include "FoodDatabase.h"
#include "MealPlan.h"
#include "DailyLog.h"
#include "FoodRecommender.h"
#include <iostream>
#include <iomanip>

using namespace std;

class DietPlannerSystem {
private:
    FoodDatabase database;
    DailyLog dailyLog;
    FoodRecommender recommender;
    DayEntry currentDay;
    double userCalorieGoal;

    void initializeDefaultFoods() {
        // Breakfast items
        database.insertFood(FoodItem("Oatmeal", 150, 5, 27, 3, "breakfast"));
        database.insertFood(FoodItem("Scrambled Eggs", 140, 12, 2, 10, "breakfast"));
        database.insertFood(FoodItem("Banana", 105, 1.3, 27, 0.4, "breakfast"));
        database.insertFood(FoodItem("Toast", 80, 3, 15, 1, "breakfast"));
        database.insertFood(FoodItem("Greek Yogurt", 100, 17, 6, 0.4, "breakfast"));
        
        // Lunch items
        database.insertFood(FoodItem("Grilled Chicken Breast", 165, 31, 0, 3.6, "lunch"));
        database.insertFood(FoodItem("Brown Rice", 215, 5, 45, 1.8, "lunch"));
        database.insertFood(FoodItem("Caesar Salad", 180, 8, 15, 10, "lunch"));
        database.insertFood(FoodItem("Chicken Sandwich", 320, 25, 35, 9, "lunch"));
        database.insertFood(FoodItem("Vegetable Soup", 90, 3, 15, 2, "lunch"));
        
        // Dinner items
        database.insertFood(FoodItem("Grilled Salmon", 280, 25, 0, 18, "dinner"));
        database.insertFood(FoodItem("Steamed Broccoli", 55, 4, 11, 0.6, "dinner"));
        database.insertFood(FoodItem("Quinoa", 220, 8, 39, 3.6, "dinner"));
        database.insertFood(FoodItem("Beef Steak", 271, 26, 0, 18, "dinner"));
        database.insertFood(FoodItem("Pasta", 200, 7, 40, 1.5, "dinner"));
        
        // Snacks
        database.insertFood(FoodItem("Apple", 95, 0.5, 25, 0.3, "snack"));
        database.insertFood(FoodItem("Almonds", 164, 6, 6, 14, "snack"));
        database.insertFood(FoodItem("Protein Bar", 200, 20, 25, 6, "snack"));
        database.insertFood(FoodItem("Orange", 62, 1.2, 15, 0.2, "snack"));
        database.insertFood(FoodItem("Carrots", 41, 0.9, 10, 0.2, "snack"));
        
        cout << "✓ Default food database loaded!" << endl;
    }

public:
    DietPlannerSystem(double calorieGoal = 2000) {
        userCalorieGoal = calorieGoal;
        currentDay = DayEntry(dailyLog.getCurrentDate(), calorieGoal);
        initializeDefaultFoods();
    }

    // Add custom food to database
    void addCustomFood() {
        string name, category;
        double calories, protein, carbs, fats;

        cin.ignore();
        cout << "\nEnter food name: ";
        getline(cin, name);
        
        cout << "Enter calories: ";
        cin >> calories;
        
        cout << "Enter protein (g): ";
        cin >> protein;
        
        cout << "Enter carbs (g): ";
        cin >> carbs;
        
        cout << "Enter fats (g): ";
        cin >> fats;
        
        cin.ignore();
        cout << "Enter category (breakfast/lunch/dinner/snack): ";
        getline(cin, category);

        FoodItem newFood(name, calories, protein, carbs, fats, category);
        database.insertFood(newFood);
    }

    // Search and display food
    void searchFood() {
        string name;
        cin.ignore();
        cout << "\nEnter food name to search: ";
        getline(cin, name);

        FoodItem* food = database.searchFood(name);
        if (food != nullptr) {
            food->display();
        } else {
            cout << "✗ Food not found in database!" << endl;
        }
    }

    // Add food to current meal
    void addFoodToMeal() {
        string foodName, mealType;
        double quantity;

        cin.ignore();
        cout << "\nEnter food name: ";
        getline(cin, foodName);

        FoodItem* food = database.searchFood(foodName);
        if (food == nullptr) {
            cout << "✗ Food not found! Please add it to database first." << endl;
            return;
        }

        cout << "Enter meal type (breakfast/lunch/dinner/snack): ";
        getline(cin, mealType);

        cout << "Enter quantity (servings): ";
        cin >> quantity;

        if (mealType == "breakfast") {
            currentDay.breakfast.addFood(*food, quantity);
        } else if (mealType == "lunch") {
            currentDay.lunch.addFood(*food, quantity);
        } else if (mealType == "dinner") {
            currentDay.dinner.addFood(*food, quantity);
        } else if (mealType == "snack") {
            currentDay.snacks.addFood(*food, quantity);
        } else {
            cout << "✗ Invalid meal type!" << endl;
        }
    }

    // View current day plan
    void viewCurrentDay() {
        currentDay.display();
    }

    // Save and start new day
    void saveDayAndStartNew() {
        dailyLog.addDayEntry(currentDay);
        currentDay = DayEntry(dailyLog.getCurrentDate(), userCalorieGoal);
        cout << "\n✓ Previous day saved! Started new day." << endl;
    }

    // View log history
    void viewLogHistory() {
        int choice;
        cout << "\n1. View all history" << endl;
        cout << "2. View last N days" << endl;
        cout << "Enter choice: ";
        cin >> choice;

        if (choice == 1) {
            dailyLog.displayAll();
        } else if (choice == 2) {
            int n;
            cout << "Enter number of days: ";
            cin >> n;
            dailyLog.displayLastNDays(n);
        }
    }

    // Get food recommendations
    void getFoodRecommendations() {
        // Build heap from all foods
        recommender.buildHeap(database.getAllFoods());

        int choice;
        cout << "\n1. Top 10 lowest calorie foods" << endl;
        cout << "2. Foods within calorie budget" << endl;
        cout << "Enter choice: ";
        cin >> choice;

        if (choice == 1) {
            recommender.displayRecommendations(10);
        } else if (choice == 2) {
            double budget;
            cout << "Enter calorie budget: ";
            cin >> budget;
            recommender.displayWithinBudget(budget);
        }
    }

    // Display statistics
    void displayStatistics() {
        cout << "\n╔════════════════════════════════════════════╗" << endl;
        cout << "║            DIET STATISTICS                 ║" << endl;
        cout << "╚════════════════════════════════════════════╝" << endl;

        cout << "\nCurrent Day Total: " << currentDay.getTotalCalories() 
             << " / " << userCalorieGoal << " kcal" << endl;

        if (!dailyLog.isEmpty()) {
            cout << "Average Daily Calories: " << fixed << setprecision(1) 
                 << dailyLog.getAverageCalories() << " kcal" << endl;
            cout << "Total Days Logged: " << dailyLog.getSize() << endl;
        }

        cout << "Total Foods in Database: " << database.getSize() << endl;
    }

    // View all foods in database
    void viewAllFoods() {
        database.displayAllFoods();
    }

    // Set calorie goal
    void setCalorieGoal() {
        cout << "\nEnter your daily calorie goal: ";
        cin >> userCalorieGoal;
        currentDay.dailyGoal = userCalorieGoal;
        cout << "✓ Calorie goal updated to " << userCalorieGoal << " kcal" << endl;
    }
};

#endif // DIETPLANNERSYSTEM_H