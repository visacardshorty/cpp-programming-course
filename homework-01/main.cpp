#include <iostream>
#include <vector>
#include <list>
#include <set>
#include <map>

template<typename Container>
void printRangeBased(const Container& container) {
    std::cout << "Range-based loop: ";
    for (const auto& element : container) {
        std::cout << element << " ";
    }
    std::cout << std::endl;
}

template<typename Key, typename Value>
void printRangeBased(const std::map<Key, Value>& container) {
    std::cout << "Range-based loop (map): ";
    for (const auto& pair : container) {
        std::cout << "{" << pair.first << ", " << pair.second << "} ";
    }
    std::cout << std::endl;
}

template<typename Container>
void printWithIterator(const Container& container) {
    std::cout << "Iterator-based loop: ";
    for (auto it = container.begin(); it != container.end(); ++it) {
        std::cout << *it << " ";
    }
    std::cout << std::endl;
}

template<typename Key, typename Value>
void printWithIterator(const std::map<Key, Value>& container) {
    std::cout << "Iterator-based loop (map): ";
    for (auto it = container.begin(); it != container.end(); ++it) {
        std::cout << "{" << it->first << ", " << it->second << "} ";
    }
    std::cout << std::endl;
}

int main() {
    std::vector<int> vec = {1, 2, 3, 4};
    std::list<std::string> lst = {"hello", "world"};
    std::set<double> st = {3.14, 2.71, 1.41};
    std::map<std::string, int> mp = {{"one", 1}, {"two", 2}};

    printRangeBased(vec);
    printWithIterator(vec);

    printRangeBased(lst);
    printWithIterator(lst);

    printRangeBased(st);
    printWithIterator(st);

    printRangeBased(mp);
    printWithIterator(mp);

    return 0;
}
