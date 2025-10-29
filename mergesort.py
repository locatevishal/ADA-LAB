import random
import time
import matplotlib.pyplot as plt

# Merge function
def merge(arr, left, mid, right):
    L = arr[left:mid+1]
    R = arr[mid+1:right+1]
    i = j = 0
    k = left

    while i < len(L) and j < len(R):
        if L[i] <= R[j]:
            arr[k] = L[i]
            i += 1
        else:
            arr[k] = R[j]
            j += 1
        k += 1

    while i < len(L):
        arr[k] = L[i]
        i += 1
        k += 1

    while j < len(R):
        arr[k] = R[j]
        j += 1
        k += 1

# MergeSort function
def merge_sort(arr, left, right):
    if left < right:
        mid = (left + right) // 2
        merge_sort(arr, left, mid)
        merge_sort(arr, mid+1, right)
        merge(arr, left, mid, right)

# Function to measure time for given input size
def measure_time(n):
    arr = [random.randint(0, 100000) for _ in range(n)]
    start = time.time()
    merge_sort(arr, 0, n-1)
    end = time.time()
    return end - start

# Input sizes
sizes = [10, 50, 100, 500, 1000, 3000, 5000, 6000, 7000, 8000,10000]
times = []

# Collect execution times
for n in sizes:
    t = measure_time(n)
    times.append(t)
    print(f"n={n}, time={t:.6f} sec")

# Plot the graph
plt.plot(sizes, times, marker='o', linestyle='-', color='b')
plt.title("Merge Sort Time Complexity")
plt.xlabel("Input Size (n)")
plt.ylabel("Time (seconds)")
plt.grid(True)
plt.show()
