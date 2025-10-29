

#include <stdio.h>
#include <stdlib.h> 

// 1. Define a structure for an item
typedef struct {
    int value;
    int weight;
    double ratio;
} Item;

// 2. Comparison function for qsort (sorts descending by ratio)
int compareItems(const void *a, const void *b) {
    double ratio_a = ((Item*)a)->ratio;
    double ratio_b = ((Item*)b)->ratio;

    if (ratio_a < ratio_b) return 1;    // a comes after b (descending)
    if (ratio_a > ratio_b) return -1;   // a comes before b
    return 0;
}

void solveFractionalKnapsack(Item items[], int n, int capacity) {
    // a. Calculate Ratios
    for (int i = 0; i < n; i++) {
        // Must use (double) to ensure floating-point division
        items[i].ratio = (double)items[i].value / items[i].weight;
    }

    // b. Sort Items by Ratio (Descending)
    // qsort is a standard, efficient C sorting function
    qsort(items, n, sizeof(Item), compareItems);

    double current_weight = 0.0;
    double total_value = 0.0;
    double remaining_capacity = (double)capacity;

    // c. Fill Greedily
    printf("\n--- Filling Knapsack ---\n");
    for (int i = 0; i < n; i++) {
        if (remaining_capacity <= 0) {
            break; // Knapsack is full
        }

        if (items[i].weight <= remaining_capacity) {
            // Take WHOLE item
            remaining_capacity -= items[i].weight;
            total_value += items[i].value;
            printf("Item %d: Taken WHOLE (Weight: %d, Value: %d). Remaining Cap: %.2f\n",
                   i + 1, items[i].weight, items[i].value, remaining_capacity);
        } else {
            // Take FRACTIONAL part
            double fraction = remaining_capacity / items[i].weight;
            double value_gained = fraction * items[i].value;

            total_value += value_gained;
            remaining_capacity = 0; // Knapsack is now exactly full

            printf("Item %d: Taken FRACTION (Fraction: %.2f, Value Gained: %.2f). Remaining Cap: 0.00\n",
                   i + 1, fraction, value_gained);
        }
    }

    printf("\nMaximum Total Value: %.2f\n", total_value);
}

int main() {
    int n, capacity;
    printf("Enter the number of items: ");
    scanf("%d", &n);
    printf("Enter the capacity of your knapsack: ");
    scanf("%d", &capacity);

    Item items[n]; // Array of structures

    for (int i = 0; i < n; i++) {
        printf("Enter the value of item %d: ", i + 1);
        scanf("%d", &items[i].value);
        printf("Enter the weight of item %d: ", i + 1);
        scanf("%d", &items[i].weight);
    }

    solveFractionalKnapsack(items, n, capacity);

    return 0;
}
