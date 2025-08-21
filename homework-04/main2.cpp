#include <iostream>
#include <vector>
#include <string>
#include <thread>
#include <future>
#include <chrono>

class Order {
public:
    int id;
    std::vector<std::string> items;
    double totalPrice = 0.0;
    std::string status;

    Order(int id, std::vector<std::string> items)
        : id(id), items(items), status("raw") {}
};

class OrderProcessor {
public:
    std::vector<Order> validateOrders(const std::vector<Order>& rawOrders) {
        std::vector<Order> valid;
        for (const auto& o : rawOrders) {
            if (!o.items.empty()) {
                Order copy = o;
                copy.status = "validated";
                valid.push_back(copy);
            }
        }
        std::cout << "Validation completed.\n";
        return valid;
    }

    std::vector<Order> calculatePricing(const std::vector<Order>& validOrders) {
        std::vector<Order> priced;
        for (auto o : validOrders) {
            o.totalPrice = o.items.size() * 10.0;
            o.status = "priced";
            priced.push_back(o);
        }
        std::cout << "Pricing calculated.\n";
        return priced;
    }

    std::vector<Order> checkInventory(const std::vector<Order>& pricedOrders) {
        std::vector<Order> available;
        for (auto o : pricedOrders) {
            o.status = "in stock";
            available.push_back(o);
        }
        std::cout << "Inventory checked.\n";
        return available;
    }

    void generateInvoices(const std::vector<Order>& finalOrders) {
        for (const auto& o : finalOrders) {
            std::cout << "Invoice for order #" << o.id
                      << ": $" << o.totalPrice << " [" << o.status << "]\n";
        }
        std::cout << "Invoices sent.\n";
    }
};

int main() {
    OrderProcessor processor;
    std::vector<Order> rawOrders = {
        {1, {"item1", "item2"}},
        {2, {"item3"}},
        {3, {}},
        {4, {"item4", "item5", "item6"}}
    };

    auto future1 = std::async(std::launch::async, [&] {
        return processor.validateOrders(rawOrders);
    });

    auto future2 = std::async(std::launch::async, [&] {
        auto valid = future1.get();
        return processor.calculatePricing(valid);
    });

    auto future3 = std::async(std::launch::async, [&] {
        auto priced = future2.get();
        return processor.checkInventory(priced);
    });

    auto future4 = std::async(std::launch::async, [&] {
        auto finalOrders = future3.get();
        processor.generateInvoices(finalOrders);
    });

    future4.get();
    return 0;
}
