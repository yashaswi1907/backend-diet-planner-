// Step 1: Define the Food Item Structure and Basic Classes
// File: FoodItem.h

#ifndef FOODITEM_H
#define FOODITEM_H

#include <string>
#include <iostream>

using namespace std;

// Food Item Class - stores nutritional information
class FoodItem {
private:
    string name;
    double calories;
    double protein;    // in grams
    double carbs;      // in grams
    double fats;       // in grams
    string category;   // breakfast, lunch, dinner, snack

public:
    // Constructor
    FoodItem(string n = "", double cal = 0.0, double prot = 0.0, 
             double carb = 0.0, double fat = 0.0, string cat = "general") {
        name = n;
        calories = cal;
        protein = prot;
        carbs = carb;
        fats = fat;
        category = cat;
    }

    // Getters
    string getName() const { return name; }
    double getCalories() const { return calories; }
    double getProtein() const { return protein; }
    double getCarbs() const { return carbs; }
    double getFats() const { return fats; }
    string getCategory() const { return category; }

    // Setters
    void setName(string n) { name = n; }
    void setCalories(double cal) { calories = cal; }
    void setProtein(double prot) { protein = prot; }
    void setCarbs(double carb) { carbs = carb; }
    void setFats(double fat) { fats = fat; }
    void setCategory(string cat) { category = cat; }

    // Display food information
    void display() const {
        cout << "\n━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━" << endl;
        cout << "Food: " << name << endl;
        cout << "Category: " << category << endl;
        cout << "Calories: " << calories << " kcal" << endl;
        cout << "Protein: " << protein << "g | Carbs: " << carbs 
             << "g | Fats: " << fats << "g" << endl;
        cout << "━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━" << endl;
    }

    // Overload < operator for heap comparison (min-heap based on calories)
    bool operator<(const FoodItem& other) const {
        return calories < other.calories;
    }

    // Overload > operator for heap comparison
    bool operator>(const FoodItem& other) const {
        return calories > other.calories;
    }
};

#endif // FOODITEM_H