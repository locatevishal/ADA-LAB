import random
import time
import matplotlib.pyplot as plt

# Selection Sort
def selection_sort(arr):
    n = len(arr)
    for i in range(n - 1):
        min_index = i
        for j in range(i + 1, n):
            if arr[j] < arr[min_index]:
                min_index = j
        arr[i], arr[min_index] = arr[min_index], arr[i]  

def measure_time(n, runs=200):  
    start = time.time()
    for _ in range(runs):
        arr = [random.randint(0, 100000) for _ in range(n)]
        selection_sort(arr)
    end = time.time()
    return (end - start) / runs   


sizes = [10, 50, 100, 500, 1000, 3000, 5000, 6000, 7000, 8000, 10000]
times = []


for n in sizes:
    t = measure_time(n)
    times.append(t)
    print(f"n={n}, time={t:.6f} sec")

# Plot graph
plt.plot(sizes, times, marker='o', linestyle='-', color='b')
plt.title("Selection Sort Time Complexity")
plt.xlabel("Input Size (n)")
plt.ylabel("Average Time (seconds)")
plt.grid(True)
plt.show()
