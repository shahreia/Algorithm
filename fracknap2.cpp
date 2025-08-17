#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

// Structure for an item which stores weight and corresponding value
struct Item {
    int value, weight;

    // Constructor
    Item(int v, int w) {
        value = v;
        weight = w;
    }
};

// Comparison function to sort items by value/weight ratio
bool compare(Item a, Item b) {
    double r1 = (double)a.value / a.weight;
    double r2 = (double)b.value / b.weight;
    return r1 > r2;
}

// Function to return maximum value we can put in a knapsack of capacity W
double fractionalKnapsack(int W, vector<Item>& items) {
    // Sort items by value/weight ratio
    sort(items.begin(), items.end(), compare);

    double totalValue = 0.0;

    for (size_t i = 0; i < items.size(); ++i) {
        if (W == 0)
            break;

        if (items[i].weight <= W) {
            W -= items[i].weight;
            totalValue += items[i].value;
        } else {
            totalValue += items[i].value * ((double)W / items[i].weight);
            W = 0;
        }
    }

    return totalValue;
}

int main() {
    int W = 50;

    // Instead of initializer list, use push_back()
    vector<Item> items;
    items.push_back(Item(60, 10));
    items.push_back(Item(100, 20));
    items.push_back(Item(120, 30));

    double maxValue = fractionalKnapsack(W, items);
    cout << "Maximum value in Knapsack = " << maxValue << endl;

    return 0;
}
