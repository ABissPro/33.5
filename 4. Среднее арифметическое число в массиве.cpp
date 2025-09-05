#include <iostream>

template <typename T, size_t Size>
void input(T(&array)[Size]) {
    std::cout << "Fill the array (" << Size << " elements): ";
    for (size_t i = 0; i < Size; ++i) {
        while (!(std::cin >> array[i])) {
            std::cin.clear();
            std::cin.ignore(10000, '\n');
            std::cout << "Invalid input. Please enter a valid number: ";
        }
    }
}

template <typename T, size_t Size>
double calculateMean(const T(&array)[Size]) {
    double sum = 0.0;
    for (size_t i = 0; i < Size; ++i) {
        sum += static_cast<double>(array[i]);
    }
    return sum / Size;
}

int main() {
    const size_t arraySize = 8;
    int choice;
    std::cout << "Choose data type (1 - int, 2 - double, 3 - float): ";
    std::cin >> choice;

    switch (choice) {
    case 1: {
        int intArray[arraySize];
        input(intArray);
        double mean = calculateMean(intArray);
        std::cout << "Arithmetic mean: " << mean << std::endl;
        break;
    }
    case 2: {
        double doubleArray[arraySize];
        input(doubleArray);
        double mean = calculateMean(doubleArray);
        std::cout << "Arithmetic mean: " << mean << std::endl;
        break;
    }
    case 3: {
        float floatArray[arraySize];
        input(floatArray);
        double mean = calculateMean(floatArray);
        std::cout << "Arithmetic mean: " << mean << std::endl;
        break;
    }
    default:
        std::cout << "Invalid choice!" << std::endl;
        return 1;
    }

    return 0;
}﻿
