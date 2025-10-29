import time
import matplotlib.pyplot as plt

# Plain recursive Fibonacci (exponential time)
def fibonacci_recursive(n):
    if n == 1 or n == 2:
        return n - 1
    else:
        return fibonacci_recursive(n - 1) + fibonacci_recursive(n - 2)

# Measure execution time
def measure_time(n):
    start = time.time()
    fibonacci_recursive(n)
    end = time.time()
    return end - start

def main():
    # Only small n values because exponential time grows very fast
    n_values = list(range(5, 35, 5))  # n = 5,10,15,20,25,30
    times = []

    for n in n_values:
        t = measure_time(n)
        times.append(t)
        print(f"n={n}, time={t:.6f} sec")

    # Plot time vs n
    plt.plot(n_values, times, marker='o', color="red", label="Plain Recursive Fibonacci")
    plt.xlabel("n (Fibonacci index)")
    plt.ylabel("Execution time (seconds)")
    plt.title("Time Complexity of Plain Recursive Fibonacci (O(2^n))")
    plt.legend()
    plt.grid(True)
    plt.show()

if __name__ == "__main__":
    main()
