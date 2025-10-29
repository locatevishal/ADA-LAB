import random
import time
import matplotlib.pyplot as plt

def linear_search(arr, target):
    for i in range(len(arr)):
        if arr[i] == target:
            return i
    return -1

def generate_random_array(n):
    return [random.randint(0, 100000) for _ in range(n)]

# Input sizes
sizes = [10, 50, 100, 500, 1000, 3000, 5000, 6000, 7000, 8000]
times = []

for n in sizes:
    arr = generate_random_array(n)
    target_element = random.choice(arr)  # pick a random element from the array
    
    start = time.time()
    
    # repeat 10000 times like in your C code
    for _ in range(10000):
        linear_search(arr, target_element)
    
    end = time.time()
    
    time_taken = (end - start) / 1000.0   # dividing by 1000 for fairness
    times.append(time_taken)
    print(f"Time taken for {n} elements: {time_taken:.6f} seconds")

# Plotting
plt.figure(figsize=(8, 5))
plt.plot(sizes, times, marker='o', linestyle='-', color='b')
plt.title("Linear Search Time vs Input Size")
plt.xlabel("Input Size (n)")
plt.ylabel("Time (seconds)")
plt.grid(True)
plt.show()
