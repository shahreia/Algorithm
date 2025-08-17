#include <iostream>
using namespace std;
void swap(double& a, double& b) {
    double temp = a;
    a = b;
    b = temp;
}

int main() {
    int n;
    float capacity;

    cout << "Enter number of items: ";
    cin >> n;
    float value[n], weight[n], ratio[n];
    cout << "Enter value and weight of each item:\n";
    for (int i = 0; i < n; i++) {
        cin >> value[i] >> weight[i];
        ratio[i] = value[i] / weight[i]; 
    }

    cout << "Enter knapsack capacity: ";
    cin >> capacity;

    for (int i = 0; i < n - 1; i++) {
        for (int j = i + 1; j < n; j++) {
            if (ratio[i] < ratio[j]) {
                swap(ratio[i], ratio[j]);
                swap(value[i], value[j]);
                swap(weight[i], weight[j]);
            }
        }
    }

    float totalValue = 0;
    for (int i = 0; i < n; i++) {
        if (capacity >= weight[i]) {

            totalValue += value[i];
            capacity -= weight[i];
        } else {
    
            totalValue += ratio[i] * capacity;
            break;
        }
    }

    cout << "Maximum value in knapsack = " << totalValue << endl;

    return 0;
}
