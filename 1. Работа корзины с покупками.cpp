
#include <iostream>
#include <string>
#include <map>
#include <stdexcept>
#include <sstream>

int main() {
    std::map<std::string, int> store;
    std::map<std::string, int> cart;
    std::string input;

    std::cout << "Fill the store database (article and quantity). Enter 'end' to finish." << std::endl;

    while (true) {
        std::cout << "Enter article: ";
        std::getline(std::cin, input);
        if (input == "end") break;

        std::string article = input;
        int quantity;

        std::cout << "Enter quantity: ";
        std::getline(std::cin, input);
        try {
            quantity = std::stoi(input);
            if (quantity <= 0) throw std::invalid_argument("Quantity must be positive.");
        }
        catch (const std::exception& e) {
            std::cout << "Error: " << e.what() << std::endl;
            continue;
        }

        store[article] = quantity;
    }

    std::cout << "Database filled. Now you can manage your cart." << std::endl;

    while (true) {
        std::cout << "Enter command (add/remove/exit): ";
        std::getline(std::cin, input);
        if (input == "exit") break;

        std::string command, article;
        int quantity;

        std::istringstream iss(input);
        iss >> command;

        if (command != "add" && command != "remove") {
            std::cout << "Unknown command." << std::endl;
            continue;
        }

        std::cout << "Enter article: ";
        std::getline(std::cin, article);
        std::cout << "Enter quantity: ";
        std::getline(std::cin, input);

        try {
            quantity = std::stoi(input);
            if (quantity <= 0) throw std::invalid_argument("Quantity must be positive.");
        }
        catch (const std::exception& e) {
            std::cout << "Error: " << e.what() << std::endl;
            continue;
        }

        try {
            if (command == "add") {
                if (store.find(article) == store.end()) {
                    throw std::invalid_argument("Article not found in database.");
                }
                if (quantity > store[article]) {
                    throw std::runtime_error("Not enough products in stock.");
                }
                cart[article] += quantity;
                std::cout << "Product added to cart." << std::endl;
            }
            else if (command == "remove") {
                if (cart.find(article) == cart.end() || cart[article] < quantity) {
                    throw std::runtime_error("Cannot remove more products than are in the cart.");
                }
                cart[article] -= quantity;
                if (cart[article] == 0) {
                    cart.erase(article);
                }
                std::cout << "Product removed from cart." << std::endl;
            }
        }
        catch (const std::exception& e) {
            std::cout << "Error: " << e.what() << std::endl;
        }
    }

    return 0;
}