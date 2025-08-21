#include <iostream>
#include <thread>
#include <vector>
#include <random>
#include <mutex>
#include <atomic>

class SafeBankAccount {
private:
    double balance = 1000.0;
    mutable std::mutex balance_mutex;

public:
    void deposit(double amount) {
        std::lock_guard<std::mutex> lock(balance_mutex);
        balance += amount;
    }

    bool withdraw(double amount) {
        std::lock_guard<std::mutex> lock(balance_mutex);
        if (balance >= amount) {
            balance -= amount;
            return true;
        }
        return false;
    }

    double get_balance() const {
        std::lock_guard<std::mutex> lock(balance_mutex);
        return balance;
    }
};

class SafeBankStatistics {
private:
    std::atomic<int> transaction_count{0};
    double total_amount = 0.0;
    mutable std::mutex amount_mutex;

public:
    void record_transaction(double amount) {
        transaction_count++;
        std::lock_guard<std::mutex> lock(amount_mutex);
        total_amount += amount;
    }

    int get_total_transactions() const {
        return transaction_count.load();
    }

    double get_total_amount() const {
        std::lock_guard<std::mutex> lock(amount_mutex);
        return total_amount;
    }
};

void cashier_work(SafeBankAccount& account, SafeBankStatistics& stats, int id) {
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> op_dist(0, 1);
    std::uniform_int_distribution<> deposit_dist(50, 500);
    std::uniform_int_distribution<> withdraw_dist(10, 200);

    for (int i = 0; i < 100; ++i) {
        if (op_dist(gen)) {
            double amount = deposit_dist(gen);
            account.deposit(amount);
            stats.record_transaction(amount);
        } else {
            double amount = withdraw_dist(gen);
            if (account.withdraw(amount)) {
                stats.record_transaction(amount);
            }
        }
    }
}

int main() {
    SafeBankAccount account;
    SafeBankStatistics stats;

    std::vector<std::thread> threads;
    for (int i = 0; i < 5; ++i) {
        threads.emplace_back(cashier_work, std::ref(account), std::ref(stats), i);
    }

    for (auto& t : threads) t.join();

    std::cout << "=== Bank Simulation Results (Safe) ===\n";
    std::cout << "Final balance: " << account.get_balance() << "\n";
    std::cout << "Total transactions: " << stats.get_total_transactions() << "\n";
    std::cout << "Total transaction amount: " << stats.get_total_amount() << "\n";
    std::cout << "All cashiers completed work safely!\n";
}
