import random
import time
import matplotlib.pyplot as plt

def binary_search(arr, target):
    low, high = 0, len(arr) - 1
    while low <= high:
        mid = (low + high) // 2
        if arr[mid] == target:
            return mid
        elif arr[mid] > target:
            high = mid - 1
        else:
            low = mid + 1
    return -1

def merge_sort(arr):
    if len(arr) > 1:
        mid = len(arr) // 2
        L = arr[:mid]
        R = arr[mid:]

        merge_sort(L)
        merge_sort(R)

        i = j = k = 0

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

def generate_random_array(n):
    return [random.randint(0, 100000) for _ in range(n)]

# Input sizes
sizes = [10, 50, 100, 500, 1000, 3000, 5000, 6000, 7000, 8000]
times = []

for n in sizes:
    arr = generate_random_array(n)
    merge_sort(arr)   # Sort before binary search
    target_element = random.choice(arr)

    start = time.time()

    # Run binary search 100000 times (like C code)
    for _ in range(100000):
        binary_search(arr, target_element)

    end = time.time()
    time_taken = (end - start) / 1000.0   # divide by 1000 for fairness
    times.append(time_taken)
    print(f"Time taken for {n} elements: {time_taken:.6f} seconds")

# Plotting
plt.figure(figsize=(8, 5))
plt.plot(sizes, times, marker='o', linestyle='-', color='g')
plt.title("Binary Search Time vs Input Size")
plt.xlabel("Input Size (n)")
plt.ylabel("Time (seconds)")
plt.grid(True)
plt.show()
