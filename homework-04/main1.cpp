#include <iostream>
#include <vector>
#include <thread>
#include <future>
#include <cmath>

unsigned long long factorial(int n) {
    unsigned long long res = 1;
    for (int i = 2; i <= n; ++i) res *= i;
    return res;
}

unsigned long long sumOfSquares(int n) {
    unsigned long long sum = 0;
    for (int i = 1; i <= n; ++i) sum += i * i;
    return sum;
}

std::vector<unsigned long long> fibonacci(int n) {
    std::vector<unsigned long long> fib = {0, 1};
    for (int i = 2; i <= n; ++i)
        fib.push_back(fib[i - 1] + fib[i - 2]);
    return fib;
}

std::vector<int> primesUpTo(int limit) {
    std::vector<int> primes;
    for (int num = 2; num <= limit; ++num) {
        bool isPrime = true;
        for (int i = 2; i <= std::sqrt(num); ++i) {
            if (num % i == 0) {
                isPrime = false;
                break;
            }
        }
        if (isPrime) primes.push_back(num);
    }
    return primes;
}

int main() {
    auto future1 = std::async(std::launch::async, [] {
        std::cout << "Factorial of 15 = " << factorial(15) << "\n";
    });

    auto future2 = std::async(std::launch::async, [] {
        std::cout << "Sum of squares up to 1000 = " << sumOfSquares(1000) << "\n";
    });

    auto future3 = std::async(std::launch::async, [] {
        auto fib = fibonacci(30);
        std::cout << "Fibonacci sequence up to 30th element: ";
        for (auto x : fib) std::cout << x << " ";
        std::cout << "\n";
    });

    auto future4 = std::async(std::launch::async, [] {
        auto primes = primesUpTo(100);
        std::cout << "Prime numbers up to 100: ";
        for (auto x : primes) std::cout << x << " ";
        std::cout << "\n";
    });

    future1.get();
    future2.get();
    future3.get();
    future4.get();

    return 0;
}
