import time
import matplotlib.pyplot as plt

# Iterative Fibonacci using two variables
def fibonacci_var(n):
    if n == 1 or n == 2:
        return n - 1
    
    n1, n2 = 0, 1
    next_term = None
    
    for _ in range(3, n + 1):
        next_term = n1 + n2
        n1, n2 = n2, next_term
    
    return next_term

# Measure execution time
def measure_time(n):
    start = time.time()
    fibonacci_var(n)
    end = time.time()
    return end - start

def main():
    n_values = list(range(10000, 200001, 20000))  # n = 10k,30k,...,200k
    times = []

    for n in n_values:
        t = measure_time(n)
        times.append(t)
        print(f"n={n}, time={t:.8f} sec")

    # Plot time vs n
    plt.plot(n_values, times, marker='^', color="blue", label="Fibonacci (2 variables)")
    plt.xlabel("n (Fibonacci index)")
    plt.ylabel("Execution time (seconds)")
    plt.title("Time Complexity of Fibonacci (Iterative, O(1) space)")
    plt.legend()
    plt.grid(True)
    plt.show()

if __name__ == "__main__":
    main()
