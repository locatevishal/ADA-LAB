import random
import time
import matplotlib.pyplot as plt
import sys
sys.setrecursionlimit(2000)  # increase recursion limit if needed

# Recursive function with memoization
def knapsack(W, wt, val, n, dp):
    # Base case
    if n == 0 or W == 0:
        return 0
    
    # If value already computed
    if dp[n][W] != -1:
        return dp[n][W]
    
    # If current item can be included
    if wt[n - 1] <= W:
        dp[n][W] = max(
            val[n - 1] + knapsack(W - wt[n - 1], wt, val, n - 1, dp),
            knapsack(W, wt, val, n - 1, dp)
        )
    else:
        dp[n][W] = knapsack(W, wt, val, n - 1, dp)
    
    return dp[n][W]


# Function to test time complexity
def test_knapsack_time():
    times = []
    items = [5, 10, 15, 20, 25, 30, 35, 40]  # number of items
    capacity = 100  # fixed capacity
    
    for n in items:
        # Generate random weights and values
        wt = [random.randint(1, 30) for _ in range(n)]
        val = [random.randint(10, 100) for _ in range(n)]
        
        # Initialize dp table
        dp = [[-1 for _ in range(capacity + 1)] for _ in range(n + 1)]
        
        start = time.time()
        result = knapsack(capacity, wt, val, n, dp)
        end = time.time()
        
        times.append(end - start)
        print(f"n = {n}, Max Value = {result}, Time = {end - start:.6f} sec")
    
    # Plot the graph
    plt.figure(figsize=(8, 5))
    plt.plot(items, times, marker='o')
    plt.title("0/1 Knapsack (Top-Down) Time Complexity")
    plt.xlabel("Number of Items (n)")
    plt.ylabel("Execution Time (seconds)")
    plt.grid(True)
    plt.show()


# Run test
test_knapsack_time()
