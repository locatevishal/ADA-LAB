import random
import time
import matplotlib.pyplot as plt

# Bubble Sort
def bubble_sort(arr):
    n = len(arr)
    for i in range(n - 1):
        for j in range(n - 1 - i):
            if arr[j] > arr[j + 1]:
                arr[j], arr[j + 1] = arr[j + 1], arr[j]

def measure_time(n, runs=1):  
    start = time.time()
    for _ in range(runs):
        arr = [random.randint(0, 100000) for _ in range(n)]
        bubble_sort(arr)
    end = time.time()
    return (end - start) / runs 

sizes = [10, 50, 100, 500, 1000,3000,5000,6000,7000,8000,10000]  
times = []

# Collect timings
for n in sizes:
    t = measure_time(n)
    times.append(t)
    print(f"n={n}, time={t:.6f} sec")

# Plot
plt.plot(sizes, times, marker='o', linestyle='-', color='r')
plt.title("Bubble Sort Time Complexity")
plt.xlabel("Input Size (n)")
plt.ylabel("Average Time (seconds)")
plt.grid(True)
plt.show()
