#include <iostream>
#include <vector>
#include <algorithm>
#include <stdexcept>
#include <string>
#include <sstream>

template <typename KeyType, typename ValueType>
class Registry {
private:
    std::vector<std::pair<KeyType, ValueType>> entries;

public:
    void add(const KeyType& key, const ValueType& value) {
        entries.emplace_back(key, value);
    }

    void remove(const KeyType& key) {
        auto it = std::remove_if(entries.begin(), entries.end(),
            [&key](const auto& pair) { return pair.first == key; });
        entries.erase(it, entries.end());
    }

    void print() const {
        for (const auto& pair : entries) {
            std::cout << pair.first << " : " << pair.second << std::endl;
        }
    }

    void find(const KeyType& key) const {
        bool found = false;
        for (const auto& pair : entries) {
            if (pair.first == key) {
                std::cout << pair.second << std::endl;
                found = true;
            }
        }
        if (!found) {
            std::cout << "No entries found for key: " << key << std::endl;
        }
    }
};

template<typename T>
T convert(const std::string& s) {
    throw std::runtime_error("Conversion not supported");
}

template<>
int convert<int>(const std::string& s) {
    return std::stoi(s);
}

template<>
double convert<double>(const std::string& s) {
    return std::stod(s);
}

template<>
std::string convert<std::string>(const std::string& s) {
    return s;
}

template <typename KeyType, typename ValueType>
void runCommands() {
    Registry<KeyType, ValueType> registry;
    std::string command;

    std::cout << "\nAvailable commands:" << std::endl;
    std::cout << "add <key> <value> - add element with key" << std::endl;
    std::cout << "remove <key> - remove all elements with key" << std::endl;
    std::cout << "print - print all elements with keys" << std::endl;
    std::cout << "find <key> - find all elements by key" << std::endl;
    std::cout << "exit - exit program" << std::endl;
    std::cout << "Enter commands:" << std::endl;

    while (true) {
        std::cout << "> ";
        std::cin >> command;

        if (command == "add") {
            std::string keyStr, valueStr;
            std::cin >> keyStr >> valueStr;
            try {
                KeyType key = convert<KeyType>(keyStr);
                ValueType value = convert<ValueType>(valueStr);
                registry.add(key, value);
                std::cout << "Element added successfully." << std::endl;
            }
            catch (const std::exception& e) {
                std::cout << "Error: " << e.what() << std::endl;
            }
        }
        else if (command == "remove") {
            std::string keyStr;
            std::cin >> keyStr;
            try {
                KeyType key = convert<KeyType>(keyStr);
                registry.remove(key);
                std::cout << "Elements with key '" << keyStr << "' removed." << std::endl;
            }
            catch (const std::exception& e) {
                std::cout << "Error: " << e.what() << std::endl;
            }
        }
        else if (command == "print") {
            std::cout << "All elements:" << std::endl;
            registry.print();
        }
        else if (command == "find") {
            std::string keyStr;
            std::cin >> keyStr;
            try {
                KeyType key = convert<KeyType>(keyStr);
                std::cout << "Found elements with key '" << keyStr << "':" << std::endl;
                registry.find(key);
            }
            catch (const std::exception& e) {
                std::cout << "Error: " << e.what() << std::endl;
            }
        }
        else if (command == "exit") {
            std::cout << "Exiting program." << std::endl;
            break;
        }
        else {
            std::cout << "Unknown command. Available commands: add, remove, print, find, exit" << std::endl;

            std::cin.clear();
            while (std::cin.get() != '\n') continue;
        }
    }
}

int main() {
    int keyType, valueType;
    std::cout << "Choose key type (1 - int, 2 - double, 3 - string): ";
    std::cin >> keyType;
    std::cout << "Choose value type (1 - int, 2 - double, 3 - string): ";
    std::cin >> valueType;

    std::cout << "\nSelected types: ";
    if (keyType == 1) std::cout << "int";
    else if (keyType == 2) std::cout << "double";
    else if (keyType == 3) std::cout << "string";

    std::cout << " for keys, ";

    if (valueType == 1) std::cout << "int";
    else if (valueType == 2) std::cout << "double";
    else if (valueType == 3) std::cout << "string";

    std::cout << " for values." << std::endl;

    if (keyType == 1 && valueType == 1) {
        runCommands<int, int>();
    }
    else if (keyType == 1 && valueType == 2) {
        runCommands<int, double>();
    }
    else if (keyType == 1 && valueType == 3) {
        runCommands<int, std::string>();
    }
    else if (keyType == 2 && valueType == 1) {
        runCommands<double, int>();
    }
    else if (keyType == 2 && valueType == 2) {
        runCommands<double, double>();
    }
    else if (keyType == 2 && valueType == 3) {
        runCommands<double, std::string>();
    }
    else if (keyType == 3 && valueType == 1) {
        runCommands<std::string, int>();
    }
    else if (keyType == 3 && valueType == 2) {
        runCommands<std::string, double>();
    }
    else if (keyType == 3 && valueType == 3) {
        runCommands<std::string, std::string>();
    }
    else {
        std::cout << "Invalid choice" << std::endl;
    }

    return 0;
}