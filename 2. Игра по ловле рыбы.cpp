#include <iostream>
#include <cstdlib>
#include <ctime>

class Fish {};
class Boot {};

int main() {
    std::srand(std::time(nullptr));

    const int size = 9;
    int field[size] = { 0 }; //0 - пусто, 1 - рыба, 2 - сапог

    int fishIndex = std::rand() % size;
    field[fishIndex] = 1;

    for (int i = 0; i < 3; ++i) {
        int bootIndex;
        do {
            bootIndex = std::rand() % size;
        } while (field[bootIndex] != 0);
        field[bootIndex] = 2;
    }

    int attempts = 0;
    try {
        while (true) {
            std::cout << "Enter sector number (1-9): ";
            int sector;
            std::cin >> sector;
            int index = sector - 1;

            if (index < 0 || index >= size) {
                std::cout << "Invalid sector! Try again." << std::endl;
                continue;
            }

            attempts++;

            if (field[index] == 1) {
                throw Fish();
            }
            else if (field[index] == 2) {
                throw Boot();
            }
            else {
                std::cout << "Empty! Cast the rod again." << std::endl;
            }
        }
    }
    catch (const Fish&) {
        std::cout << "Congratulations! You caught a fish in " << attempts << " attempts." << std::endl;
    }
    catch (const Boot&) {
        std::cout << "Failure! You caught a boot. Game over." << std::endl;
    }

    return 0;
}