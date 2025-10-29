

#include <stdio.h>

int max(int a, int b) {
    return (a > b) ? a : b;
}

int dp[100][100];  // Memoization table

int knapsack(int W, int wt[], int val[], int n) {
    if (n == 0 || W == 0)
        return 0;

    if (dp[n][W] != -1)
        return dp[n][W];

    if (wt[n - 1] <= W)
        dp[n][W] = max(
            val[n - 1] + knapsack(W - wt[n - 1], wt, val, n - 1),
            knapsack(W, wt, val, n - 1)
        );
    else
        dp[n][W] = knapsack(W, wt, val, n - 1);

    return dp[n][W];
}

// Function to print selected items
void printSelectedItems(int W, int wt[], int val[], int n) {
    printf("\nItems included:\n");
    printf("Item\tWeight\tValue\n");

    int res = dp[n][W];  // Final maximum value

    for (int i = n; i > 0 && res > 0; i--) {
        // If result comes from same row (i-1), item not included
        if (res == dp[i - 1][W])
            continue;
        else {
            // This item is included
            printf("%d\t%d\t%d\n", i, wt[i - 1], val[i - 1]);

            // Subtract its value and weight for next iteration
            res -= val[i - 1];
            W -= wt[i - 1];
        }
    }
}

int main() {
    int val[] = {60, 100, 120};
    int wt[] = {10, 20, 30};
    int W = 50;
    int n = sizeof(val) / sizeof(val[0]);

    // Initialize dp array with -1
    for (int i = 0; i <= n; i++) {
        for (int j = 0; j <= W; j++) {
            dp[i][j] = -1;
        }
    }

    int result = knapsack(W, wt, val, n);
    printf("Maximum value in Knapsack = %d\n", result);

    // Print which items were included
    printSelectedItems(W, wt, val, n);

    return 0;
}

