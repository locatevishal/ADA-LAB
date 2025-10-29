import random
import time
import matplotlib.pyplot as plt

# Insertion Sort
def insertion_sort(arr):
    for i in range(1, len(arr)):
        key = arr[i]
        j = i - 1
        while j >= 0 and arr[j] > key:
            arr[j + 1] = arr[j]
            j -= 1
        arr[j + 1] = key

# Function to measure average execution time
def measure_time(n, runs=100):  
    start = time.time()
    for _ in range(runs):
        arr = [random.randint(0, 100000) for _ in range(n)]
        insertion_sort(arr)
    end = time.time()
    return (end - start) / runs  

sizes = [10, 50, 100, 500, 1000, 3000, 5000, 6000, 7000, 8000, 10000]
times = []

for n in sizes:
    t = measure_time(n)
    times.append(t)
    print(f"n={n}, time={t:.6f} sec")

plt.plot(sizes, times, marker='o', linestyle='-', color='g')
plt.title("Insertion Sort Time Complexity")
plt.xlabel("Input Size (n)")
plt.ylabel("Average Time (seconds)")
plt.grid(True)
plt.show()
