#pragma once
#include <iostream>
#include <memory>
#include <vector>

class Sensor {
private:
    std::shared_ptr<std::vector<int>> data;

public:
    Sensor(std::shared_ptr<std::vector<int>> sharedData)
        : data(sharedData) {}

    void addReading(int value) {
        data->push_back(value);
    }

    void printReadings() const {
        std::cout << "Readings: ";
        for (int val : *data) {
            std::cout << val << " ";
        }
        std::cout << std::endl;
    }
};
