import random
import time
import matplotlib.pyplot as plt

class Item:
    def __init__(self, value, weight):
        self.value = value
        self.weight = weight
        self.ratio = value / weight

def fractional_knapsack(items, capacity):
    # Sort items by value/weight ratio (descending)
    items.sort(key=lambda x: x.ratio, reverse=True)
    total_value = 0.0
    remaining = capacity

    for item in items:
        if item.weight <= remaining:
            total_value += item.value
            remaining -= item.weight
        else:
            fraction = remaining / item.weight
            total_value += item.value * fraction
            break
    return total_value


# -------------------------------
# Measure execution time vs. n
# -------------------------------
def measure_time(max_items=5000, step=500):
    sizes = []
    times = []

    for n in range(step, max_items + 1, step):
        items = [Item(random.uniform(10, 1000), random.uniform(1, 100)) for _ in range(n)]
        capacity = random.uniform(100, 5000)

        start = time.time()
        fractional_knapsack(items, capacity)
        end = time.time()

        sizes.append(n)
        times.append(end - start)
        print(f"Items: {n}, Time: {end - start:.6f} sec")

    return sizes, times


# -------------------------------
# Main: generate plot
# -------------------------------
if __name__ == "__main__":
    sizes, times = measure_time(max_items=5000, step=500)

    plt.figure(figsize=(8, 5))
    plt.plot(sizes, times, marker='o')
    plt.title("Time Complexity of Fractional Knapsack (Greedy + Sort)")
    plt.xlabel("Number of Items (n)")
    plt.ylabel("Execution Time (seconds)")
    plt.grid(True)
    plt.show()
