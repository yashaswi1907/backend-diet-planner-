// Step 3: Linked List Implementation for Meal Plans
// File: MealPlan.h

#ifndef MEALPLAN_H
#define MEALPLAN_H

#include "FoodItem.h"
#include <iostream>
#include <iomanip>

using namespace std;

// Node for linked list
struct MealNode {
    FoodItem food;
    double quantity;  // serving size
    MealNode* next;

    MealNode(FoodItem f, double q = 1.0) : food(f), quantity(q), next(nullptr) {}
};

// Meal Plan using Linked List
class MealPlan {
private:
    MealNode* head;
    string mealType;  // breakfast, lunch, dinner
    double totalCalories;
    double totalProtein;
    double totalCarbs;
    double totalFats;
    int itemCount;

    void updateTotals() {
        totalCalories = 0;
        totalProtein = 0;
        totalCarbs = 0;
        totalFats = 0;
        itemCount = 0;

        MealNode* current = head;
        while (current != nullptr) {
            totalCalories += current->food.getCalories() * current->quantity;
            totalProtein += current->food.getProtein() * current->quantity;
            totalCarbs += current->food.getCarbs() * current->quantity;
            totalFats += current->food.getFats() * current->quantity;
            itemCount++;
            current = current->next;
        }
    }

public:
    // Constructor
    MealPlan(string type = "general") {
        head = nullptr;
        mealType = type;
        totalCalories = 0;
        totalProtein = 0;
        totalCarbs = 0;
        totalFats = 0;
        itemCount = 0;
    }

    // Destructor
    ~MealPlan() {
        clear();
    }

    // Add food to meal plan
    void addFood(FoodItem food, double quantity = 1.0) {
        MealNode* newNode = new MealNode(food, quantity);
        
        if (head == nullptr) {
            head = newNode;
        } else {
            MealNode* current = head;
            while (current->next != nullptr) {
                current = current->next;
            }
            current->next = newNode;
        }
        
        updateTotals();
        cout << "✓ Added " << quantity << " serving(s) of " 
             << food.getName() << " to " << mealType << endl;
    }

    // Remove food from meal plan
    bool removeFood(string foodName) {
        if (head == nullptr) {
            cout << "Meal plan is empty!" << endl;
            return false;
        }

        // Check if head node contains the food
        if (head->food.getName() == foodName) {
            MealNode* temp = head;
            head = head->next;
            delete temp;
            updateTotals();
            cout << "✓ Removed " << foodName << " from " << mealType << endl;
            return true;
        }

        // Search in rest of the list
        MealNode* current = head;
        while (current->next != nullptr) {
            if (current->next->food.getName() == foodName) {
                MealNode* temp = current->next;
                current->next = current->next->next;
                delete temp;
                updateTotals();
                cout << "✓ Removed " << foodName << " from " << mealType << endl;
                return true;
            }
            current = current->next;
        }

        cout << "✗ Food not found in " << mealType << endl;
        return false;
    }

    // Clear entire meal plan
    void clear() {
        while (head != nullptr) {
            MealNode* temp = head;
            head = head->next;
            delete temp;
        }
        totalCalories = 0;
        totalProtein = 0;
        totalCarbs = 0;
        totalFats = 0;
        itemCount = 0;
    }

    // Display meal plan
    void display() {
        cout << "\n╔════════════════════════════════════════╗" << endl;
        cout << "║  " << setw(30) << left << mealType << "        ║" << endl;
        cout << "╚════════════════════════════════════════╝" << endl;

        if (head == nullptr) {
            cout << "  No items in this meal." << endl;
            return;
        }

        MealNode* current = head;
        int index = 1;
        
        while (current != nullptr) {
            cout << "\n" << index << ". " << current->food.getName() 
                 << " (x" << current->quantity << ")" << endl;
            cout << "   Calories: " << fixed << setprecision(1) 
                 << current->food.getCalories() * current->quantity << " kcal" << endl;
            cout << "   P: " << current->food.getProtein() * current->quantity 
                 << "g | C: " << current->food.getCarbs() * current->quantity 
                 << "g | F: " << current->food.getFats() * current->quantity << "g" << endl;
            current = current->next;
            index++;
        }

        cout << "\n" << string(42, '-') << endl;
        cout << "TOTAL - Calories: " << totalCalories << " kcal" << endl;
        cout << "Protein: " << totalProtein << "g | Carbs: " << totalCarbs 
             << "g | Fats: " << totalFats << "g" << endl;
    }

    // Getters
    double getTotalCalories() { return totalCalories; }
    double getTotalProtein() { return totalProtein; }
    double getTotalCarbs() { return totalCarbs; }
    double getTotalFats() { return totalFats; }
    int getItemCount() { return itemCount; }
    string getMealType() { return mealType; }
    bool isEmpty() { return head == nullptr; }
};

#endif // MEALPLAN_H