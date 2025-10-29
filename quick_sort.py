import random
import time
import matplotlib.pyplot as plt

# Quick Sort Implementation
def partition(arr, low, high):
    pivot = arr[high]
    i = low - 1
    for j in range(low, high):
        if arr[j] < pivot:
            i += 1
            arr[i], arr[j] = arr[j], arr[i]
    arr[i+1], arr[high] = arr[high], arr[i+1]
    return i + 1

def quick_sort(arr, low, high):
    if low < high:
        pi = partition(arr, low, high)
        quick_sort(arr, low, pi - 1)
        quick_sort(arr, pi + 1, high)

# Function to measure average execution time
def measure_time(n, runs=500):   # reduce runs (Python slower than C)
    start = time.time()
    for _ in range(runs):
        arr = [random.randint(0, 100000) for _ in range(n)]
        quick_sort(arr, 0, n - 1)
    end = time.time()
    return (end - start) / runs   # avg per run

# Input sizes (same as your C code)
sizes = [10, 50, 100, 500, 1000, 3000, 5000, 6000, 7000, 8000, 10000]
times = []

# Collect timings
for n in sizes:
    t = measure_time(n)
    times.append(t)
    print(f"n={n}, time={t:.6f} sec")

# Plot graph
plt.plot(sizes, times, marker='o', linestyle='-', color='g')
plt.title("Quick Sort Time Complexity")
plt.xlabel("Input Size (n)")
plt.ylabel("Average Time (seconds)")
plt.grid(True)
plt.show()
