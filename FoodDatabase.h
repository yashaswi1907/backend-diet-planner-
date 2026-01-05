// Step 2: Hash Table Implementation for Fast Food Search
// File: FoodDatabase.h

#ifndef FOODDATABASE_H
#define FOODDATABASE_H

#include "FoodItem.h"
#include <vector>
#include <algorithm>

const int TABLE_SIZE = 100;

// Node for handling collisions using chaining
struct HashNode {
    FoodItem food;
    HashNode* next;

    HashNode(FoodItem f) : food(f), next(nullptr) {}
};

// Hash Table Database for storing food items
class FoodDatabase {
private:
    vector<HashNode*> table;
    int size;

    // Hash function - converts food name to index
    int hashFunction(string key) {
        int hash = 0;
        for (char c : key) {
            hash = (hash * 31 + tolower(c)) % TABLE_SIZE;
        }
        return hash;
    }

    // Convert string to lowercase for case-insensitive search
    string toLowerCase(string str) {
        transform(str.begin(), str.end(), str.begin(), ::tolower);
        return str;
    }

public:
    // Constructor
    FoodDatabase() {
        table.resize(TABLE_SIZE, nullptr);
        size = 0;
    }

    // Destructor - free memory
    ~FoodDatabase() {
        for (int i = 0; i < TABLE_SIZE; i++) {
            HashNode* current = table[i];
            while (current != nullptr) {
                HashNode* temp = current;
                current = current->next;
                delete temp;
            }
        }
    }

    // Insert food item into database
    bool insertFood(FoodItem food) {
        string key = toLowerCase(food.getName());
        int index = hashFunction(key);

        // Check if food already exists
        HashNode* current = table[index];
        while (current != nullptr) {
            if (toLowerCase(current->food.getName()) == key) {
                cout << "Food item already exists! Updating..." << endl;
                current->food = food;
                return true;
            }
            current = current->next;
        }

        // Insert new food item
        HashNode* newNode = new HashNode(food);
        newNode->next = table[index];
        table[index] = newNode;
        size++;
        
        cout << "✓ Food item added successfully!" << endl;
        return true;
    }

    // Search for food item by name
    FoodItem* searchFood(string name) {
        string key = toLowerCase(name);
        int index = hashFunction(key);

        HashNode* current = table[index];
        while (current != nullptr) {
            if (toLowerCase(current->food.getName()) == key) {
                return &(current->food);
            }
            current = current->next;
        }
        return nullptr;
    }

    // Delete food item
    bool deleteFood(string name) {
        string key = toLowerCase(name);
        int index = hashFunction(key);

        HashNode* current = table[index];
        HashNode* prev = nullptr;

        while (current != nullptr) {
            if (toLowerCase(current->food.getName()) == key) {
                if (prev == nullptr) {
                    table[index] = current->next;
                } else {
                    prev->next = current->next;
                }
                delete current;
                size--;
                cout << "✓ Food item deleted successfully!" << endl;
                return true;
            }
            prev = current;
            current = current->next;
        }
        
        cout << "✗ Food item not found!" << endl;
        return false;
    }

    // Display all food items
    void displayAllFoods() {
        cout << "\n╔════════════════════════════════════════╗" << endl;
        cout << "║       FOOD DATABASE - ALL ITEMS        ║" << endl;
        cout << "╚════════════════════════════════════════╝" << endl;
        
        int count = 0;
        for (int i = 0; i < TABLE_SIZE; i++) {
            HashNode* current = table[i];
            while (current != nullptr) {
                count++;
                current->food.display();
                current = current->next;
            }
        }
        
        if (count == 0) {
            cout << "\nNo food items in database." << endl;
        } else {
            cout << "\nTotal items: " << count << endl;
        }
    }

    // Get all foods as a vector (for sorting operations)
    vector<FoodItem> getAllFoods() {
        vector<FoodItem> foods;
        for (int i = 0; i < TABLE_SIZE; i++) {
            HashNode* current = table[i];
            while (current != nullptr) {
                foods.push_back(current->food);
                current = current->next;
            }
        }
        return foods;
    }

    // Get foods by category
    vector<FoodItem> getFoodsByCategory(string category) {
        vector<FoodItem> foods;
        string cat = toLowerCase(category);
        
        for (int i = 0; i < TABLE_SIZE; i++) {
            HashNode* current = table[i];
            while (current != nullptr) {
                if (toLowerCase(current->food.getCategory()) == cat) {
                    foods.push_back(current->food);
                }
                current = current->next;
            }
        }
        return foods;
    }

    int getSize() { return size; }
};

#endif // FOODDATABASE_H