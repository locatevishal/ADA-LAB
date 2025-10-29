import time
import matplotlib.pyplot as plt

# Iterative Fibonacci using array (similar to your C code)
def fibonacci_iter(n):
    if n == 1 or n == 2:
        return n - 1

    arr = [0] * n
    arr[0], arr[1] = 0, 1

    for i in range(2, n):
        arr[i] = arr[i - 1] + arr[i - 2]

    return arr[n - 1]

# Measure execution time
def measure_time(n):
    start = time.time()
    fibonacci_iter(n)
    end = time.time()
    return end - start

def main():
    n_values = list(range(1000, 20001, 2000))  # n = 1000,3000,...,20000
    times = []

    for n in n_values:
        t = measure_time(n)
        times.append(t)
        print(f"n={n}, time={t:.8f} sec")

    # Plot time vs n
    plt.plot(n_values, times, marker='s', color="green", label=" Fibonacci bottomup")
    plt.xlabel("n (Fibonacci index)")
    plt.ylabel("Execution time (seconds)")
    plt.title("Time Complexity of  Fibonacci bottomup")
    plt.legend()
    plt.grid(True)
    plt.show()

if __name__ == "__main__":
    main()
