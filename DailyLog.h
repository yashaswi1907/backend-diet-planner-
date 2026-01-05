// Step 4: Queue Implementation for Daily Calorie Log
// File: DailyLog.h

#ifndef DAILYLOG_H
#define DAILYLOG_H

#include "FoodItem.h"
#include "MealPlan.h"
#include <iostream>
#include <string>
#include <ctime>
#include <cstdio>

using namespace std;

// Structure to represent a daily entry
struct DayEntry {
    string date;
    MealPlan breakfast;
    MealPlan lunch;
    MealPlan dinner;
    MealPlan snacks;
    double dailyGoal;

    DayEntry(string d = "", double goal = 2000) 
        : date(d), breakfast("Breakfast"), lunch("Lunch"), 
          dinner("Dinner"), snacks("Snacks"), dailyGoal(goal) {}

    double getTotalCalories() {
        return breakfast.getTotalCalories() + 
               lunch.getTotalCalories() + 
               dinner.getTotalCalories() + 
               snacks.getTotalCalories();
    }

    void display() {
        cout << "\n╔══════════════════════════════════════════╗" << endl;
        cout << "║       DAILY LOG - " << date << "           ║" << endl;
        cout << "╚══════════════════════════════════════════╝" << endl;
        
        breakfast.display();
        lunch.display();
        dinner.display();
        snacks.display();

        double total = getTotalCalories();
        cout << "\n" << string(44, '=') << endl;
        cout << "DAILY TOTAL: " << total << " / " << dailyGoal << " kcal" << endl;
        
        if (total > dailyGoal) {
            cout << "⚠ You exceeded your daily goal by " 
                 << (total - dailyGoal) << " kcal" << endl;
        } else if (total < dailyGoal) {
            cout << "✓ You are " << (dailyGoal - total) 
                 << " kcal under your goal" << endl;
        } else {
            cout << "✓ Perfect! You met your daily goal!" << endl;
        }
    }
};

// Queue Node
struct LogNode {
    DayEntry entry;
    LogNode* next;

    LogNode(DayEntry e) : entry(e), next(nullptr) {}
};

// Queue-based Daily Log (FIFO - First In First Out)
class DailyLog {
private:
    LogNode* front;
    LogNode* rear;
    int logSize;
    int maxDays;  // Maximum days to keep in log

public:
    // Constructor
    DailyLog(int maxD = 30) {
        front = nullptr;
        rear = nullptr;
        logSize = 0;
        maxDays = maxD;
    }

    // Destructor
    ~DailyLog() {
        clear();
    }

    // Get current date as string
    string getCurrentDate() {
        time_t now = time(0);
        tm* ltm = localtime(&now);
        
        char buffer[20];
        snprintf(buffer, sizeof(buffer), "%02d-%02d-%04d", 
                ltm->tm_mday, 
                1 + ltm->tm_mon, 
                1900 + ltm->tm_year);
        
        return string(buffer);
    }

    // Add new day entry (enqueue)
    void addDayEntry(DayEntry entry) {
        LogNode* newNode = new LogNode(entry);

        if (rear == nullptr) {
            front = rear = newNode;
        } else {
            rear->next = newNode;
            rear = newNode;
        }

        logSize++;

        // If exceeded max days, remove oldest entry
        if (logSize > maxDays) {
            removeOldest();
        }

        cout << "✓ Day entry added for " << entry.date << endl;
    }

    // Remove oldest entry (dequeue)
    bool removeOldest() {
        if (front == nullptr) {
            return false;
        }

        LogNode* temp = front;
        front = front->next;

        if (front == nullptr) {
            rear = nullptr;
        }

        delete temp;
        logSize--;
        return true;
    }

    // Display all entries
    void displayAll() {
        if (front == nullptr) {
            cout << "\nNo entries in the log." << endl;
            return;
        }

        cout << "\n╔════════════════════════════════════════════╗" << endl;
        cout << "║         COMPLETE DAILY LOG HISTORY         ║" << endl;
        cout << "╚════════════════════════════════════════════╝" << endl;

        LogNode* current = front;
        while (current != nullptr) {
            current->entry.display();
            cout << "\n";
            current = current->next;
        }
    }

    // Display last N days
    void displayLastNDays(int n) {
        if (front == nullptr) {
            cout << "\nNo entries in the log." << endl;
            return;
        }

        // Count total entries
        int total = 0;
        LogNode* counter = front;
        while (counter != nullptr) {
            total++;
            counter = counter->next;
        }

        // Calculate skip count
        int skip = (total > n) ? (total - n) : 0;
        
        LogNode* current = front;
        for (int i = 0; i < skip; i++) {
            current = current->next;
        }

        cout << "\n╔════════════════════════════════════════════╗" << endl;
        cout << "║        LAST " << n << " DAYS LOG                    ║" << endl;
        cout << "╚════════════════════════════════════════════╝" << endl;

        while (current != nullptr) {
            current->entry.display();
            cout << "\n";
            current = current->next;
        }
    }

    // Get average calories for all logged days
    double getAverageCalories() {
        if (front == nullptr) return 0.0;

        double total = 0;
        int count = 0;
        LogNode* current = front;

        while (current != nullptr) {
            total += current->entry.getTotalCalories();
            count++;
            current = current->next;
        }

        return total / count;
    }

    // Clear all entries
    void clear() {
        while (front != nullptr) {
            removeOldest();
        }
    }

    // Check if log is empty
    bool isEmpty() { return front == nullptr; }
    
    // Get size
    int getSize() { return logSize; }
};

#endif // DAILYLOG_H