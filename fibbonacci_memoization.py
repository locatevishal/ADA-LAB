import time
import matplotlib.pyplot as plt

# Fibonacci with memoization
def fibonacci(n, memo):
    if n == 1 or n == 2:
        return n - 1
    if memo[n] != -1:
        return memo[n]
    memo[n] = fibonacci(n - 1, memo) + fibonacci(n - 2, memo)
    return memo[n]

# Measure execution time for Fibonacci
def measure_time(n):
    memo = [-1] * (n + 1)
    start = time.time()
    fibonacci(n, memo)
    end = time.time()
    return end - start

def main():
    n_values = list(range(5, 41, 5))  # test n = 5,10,15,...,35
    times = []

    for n in n_values:
        t = measure_time(n)
        times.append(t)
        print(f"n={n}, time={t:.6f} sec")

    # Plot time vs n
    plt.plot(n_values, times, marker='o', label="Memoized Fibonacci")
    plt.xlabel("n (Fibonacci index)")
    plt.ylabel("Execution time (seconds)")
    plt.title("Time Complexity of Memoized Fibonacci")
    plt.legend()
    plt.grid(True)
    plt.show()

if __name__ == "__main__":
    main()
