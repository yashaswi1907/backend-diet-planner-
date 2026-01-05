// Step 5: Min-Heap Implementation for Food Recommendations
// File: FoodRecommender.h

#ifndef FOODRECOMMENDER_H
#define FOODRECOMMENDER_H

#include "FoodItem.h"
#include <vector>
#include <algorithm>
#include <iostream>

using namespace std;

// Min-Heap based Food Recommender (recommends lowest calorie foods)
class FoodRecommender {
private:
    vector<FoodItem> heap;

    // Get parent index
    int parent(int i) { return (i - 1) / 2; }

    // Get left child index
    int leftChild(int i) { return 2 * i + 1; }

    // Get right child index
    int rightChild(int i) { return 2 * i + 2; }

    // Heapify up - maintain min-heap property upward
    void heapifyUp(int index) {
        while (index > 0 && heap[parent(index)].getCalories() > heap[index].getCalories()) {
            swap(heap[parent(index)], heap[index]);
            index = parent(index);
        }
    }

    // Heapify down - maintain min-heap property downward
    void heapifyDown(int index) {
        int minIndex = index;
        int left = leftChild(index);
        int right = rightChild(index);

        if (left < heap.size() && heap[left].getCalories() < heap[minIndex].getCalories()) {
            minIndex = left;
        }

        if (right < heap.size() && heap[right].getCalories() < heap[minIndex].getCalories()) {
            minIndex = right;
        }

        if (index != minIndex) {
            swap(heap[index], heap[minIndex]);
            heapifyDown(minIndex);
        }
    }

public:
    // Constructor
    FoodRecommender() {}

    // Insert food into heap
    void insert(FoodItem food) {
        heap.push_back(food);
        heapifyUp(heap.size() - 1);
    }

    // Build heap from vector of foods
    void buildHeap(vector<FoodItem> foods) {
        heap.clear();
        for (const auto& food : foods) {
            insert(food);
        }
    }

    // Get minimum calorie food (peek)
    FoodItem getMin() {
        if (heap.empty()) {
            throw runtime_error("Heap is empty!");
        }
        return heap[0];
    }

    // Extract minimum calorie food (remove and return)
    FoodItem extractMin() {
        if (heap.empty()) {
            throw runtime_error("Heap is empty!");
        }

        FoodItem minFood = heap[0];
        heap[0] = heap.back();
        heap.pop_back();

        if (!heap.empty()) {
            heapifyDown(0);
        }

        return minFood;
    }

    // Get top N lowest calorie foods
    vector<FoodItem> getTopNLowestCalorie(int n) {
        vector<FoodItem> result;
        vector<FoodItem> tempHeap = heap; // Preserve original heap

        int count = min(n, (int)heap.size());
        
        for (int i = 0; i < count; i++) {
            result.push_back(extractMin());
        }

        heap = tempHeap; // Restore heap
        return result;
    }

    // Recommend foods within calorie limit
    vector<FoodItem> recommendWithinCalories(double maxCalories) {
        vector<FoodItem> recommendations;
        
        for (const auto& food : heap) {
            if (food.getCalories() <= maxCalories) {
                recommendations.push_back(food);
            }
        }

        // Sort by calories
        sort(recommendations.begin(), recommendations.end(), 
             [](const FoodItem& a, const FoodItem& b) {
                 return a.getCalories() < b.getCalories();
             });

        return recommendations;
    }

    // Display recommendations
    void displayRecommendations(int n = 5) {
        cout << "\n╔════════════════════════════════════════════╗" << endl;
        cout << "║    TOP " << n << " LOWEST CALORIE FOODS           ║" << endl;
        cout << "╚════════════════════════════════════════════╝" << endl;

        vector<FoodItem> topFoods = getTopNLowestCalorie(n);

        if (topFoods.empty()) {
            cout << "\nNo foods available for recommendation." << endl;
            return;
        }

        for (int i = 0; i < topFoods.size(); i++) {
            cout << "\n" << (i + 1) << ". " << topFoods[i].getName() << endl;
            cout << "   Calories: " << topFoods[i].getCalories() << " kcal" << endl;
            cout << "   Category: " << topFoods[i].getCategory() << endl;
            cout << "   Macros - P: " << topFoods[i].getProtein() 
                 << "g | C: " << topFoods[i].getCarbs() 
                 << "g | F: " << topFoods[i].getFats() << "g" << endl;
        }
    }

    // Display foods within calorie budget
    void displayWithinBudget(double budget) {
        cout << "\n╔════════════════════════════════════════════╗" << endl;
        cout << "║   FOODS WITHIN " << budget << " CALORIE BUDGET     ║" << endl;
        cout << "╚════════════════════════════════════════════╝" << endl;

        vector<FoodItem> recommendations = recommendWithinCalories(budget);

        if (recommendations.empty()) {
            cout << "\nNo foods found within the calorie budget." << endl;
            return;
        }

        for (int i = 0; i < recommendations.size(); i++) {
            cout << "\n" << (i + 1) << ". " << recommendations[i].getName() << endl;
            cout << "   Calories: " << recommendations[i].getCalories() << " kcal" << endl;
            cout << "   Category: " << recommendations[i].getCategory() << endl;
        }
    }

    // Check if heap is empty
    bool isEmpty() { return heap.empty(); }

    // Get heap size
    int size() { return heap.size(); }

    // Clear heap
    void clear() { heap.clear(); }
};

#endif // FOODRECOMMENDER_H