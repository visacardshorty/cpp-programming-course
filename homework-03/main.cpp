#include "FileManager.h"
#include "Sensor.h"
#include <iostream>
#include <memory>

int main() {
    try {
        FileManager fm("output.txt");
        fm.write("Це тестовий рядок, записаний через FileManager.\n");

        auto sharedData = std::make_shared<std::vector<int>>();
        Sensor sensor1(sharedData);
        Sensor sensor2(sharedData);

        sensor1.addReading(10);
        sensor2.addReading(20);
        sensor1.addReading(30);

        std::cout << "Sensor 1: ";
        sensor1.printReadings();

        std::cout << "Sensor 2: ";
        sensor2.printReadings();

    } catch (const std::exception& ex) {
        std::cerr << "Помилка: " << ex.what() << std::endl;
    }

    return 0;
}
