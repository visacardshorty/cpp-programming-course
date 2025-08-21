#include <iostream>
#include <algorithm>
#include <vector>

class BigData {
private:
    int*   data;
    size_t size;

public:
    explicit BigData(size_t size)
        : data(new int[size]), size(size)
    {
        std::cout << "[ctor] create  (" << size << " ints)\n";
        std::fill(data, data + size, 0);
    }

    ~BigData() {
        std::cout << "[dtor] destroy (" << size << " ints)\n";
        delete[] data;
    }

    BigData(const BigData& other)
        : data(new int[other.size]), size(other.size)
    {
        std::copy(other.data, other.data + size, data);
        std::cout << "[copy‑ctor] deep copy (" << size << " ints)\n";
    }

    BigData& operator=(const BigData& other) {
        std::cout << "[copy‑op=] deep copy (" << other.size << " ints)\n";
        if (this != &other) {
            delete[] data;
            size = other.size;
            data = new int[size];
            std::copy(other.data, other.data + size, data);
        }
        return *this;
    }

    BigData(BigData&& other) noexcept
        : data(other.data), size(other.size)
    {
        other.data = nullptr;
        other.size = 0;
        std::cout << "[move‑ctor] steal resources\n";
    }

    BigData& operator=(BigData&& other) noexcept {
        std::cout << "[move‑op=] steal resources\n";
        if (this != &other) {
            delete[] data;
            data = other.data;
            size = other.size;

            other.data = nullptr;
            other.size = 0;
        }
        return *this;
    }

    void print() const {
        std::cout << "BigData{size=" << size << ", values=[";
        for (size_t i = 0; i < size; ++i) {
            std::cout << data[i] << (i + 1 == size ? "" : ", ");
        }
        std::cout << "]}\n";
    }
};

BigData makeBigData(size_t n) {
    BigData tmp(n);
    for (size_t i = 0; i < n; ++i) tmp.print();
    return tmp;
}

int main() {
    std::cout << "----- direct construction -----\n";
    BigData a(3);

    std::cout << "----- copy construction -----\n";
    BigData b = a;

    std::cout << "----- move construction -----\n";
    BigData c = makeBigData(5);

    std::cout << "----- copy assignment -----\n";
    c = b;

    std::cout << "----- move assignment -----\n";
    a = makeBigData(2);

    std::cout << "----- lambda demo -----\n";
    std::vector<int> vec{1, 2, 3, 4};
    auto add_to_each = [&vec](int inc) {
        std::for_each(vec.begin(), vec.end(),
                      [inc](int& x) { x += inc; });
    };

    add_to_each(5);
    for (int x : vec) std::cout << x << ' ';
    std::cout << '\n';

    std::cout << "----- program end -----\n";
    return 0;
}