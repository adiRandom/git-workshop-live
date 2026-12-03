// Commands:
//   ADD <item> <quantity> <price>   - add items to inventory (creates item if new)
//   SELL <item> <quantity>          - remove items from inventory if enough stock exists
//   LIST                            - print current inventory
//   HELP                            - show available commands
//   QUIT / EXIT                     - exit the program

#include <iostream>
#include <sstream>
#include <string>
#include <map>
#include <iomanip>

struct Item {
    int quantity = 0;
    double price = 0.0;
};

class Inventory {
public:
    void add(const std::string& name, int quantity, double price) {
        if (quantity <= 0) {
            std::cout << "Error: quantity must be positive.\n";
            return;
        }

        auto it = stock.find(name);
        if (it == stock.end()) {
            stock[name] = Item{quantity, price};
            std::cout << "Added new item \"" << name << "\": "
                      << quantity << " units @ $" << price << " each.\n";
        } else {
            it->second.quantity += quantity;
            std::cout << "Restocked \"" << name << "\": now "
                      << it->second.quantity << " units.\n";
        }
    }

    void sell(const std::string& name, int quantity) {
        if (quantity <= 0) {
            std::cout << "Error: quantity must be positive.\n";
            return;
        }

        auto it = stock.find(name);
        if (it == stock.end()) {
            std::cout << "Error: item \"" << name << "\" not found in inventory.\n";
            return;
        }

        if (it->second.quantity < quantity) {
            std::cout << "Error: not enough stock for \"" << name << "\". "
                      << "Available: " << it->second.quantity << ".\n";
            return;
        }

        it->second.quantity -= quantity;
        double total = quantity * it->second.price;
        std::cout << "Sold " << quantity << " x \"" << name << "\" for $"
                  << std::fixed << std::setprecision(2) << total << ".\n";
    }

    void updatePrice(const std::string& name, double price) {
        if (price < 0) {
            std::cout << "Error: price cannot be negative.\n";
            return;
        }

        auto it = stock.find(name);
        if (it == stock.end()) {
            std::cout << "Error: item \"" << name << "\" not found in inventory.\n";
            return;
        }

        it->second.price = price;
        std::cout << "Updated price of \"" << name << "\" to $"
                  << std::fixed << std::setprecision(2) << price << ".\n";
    }

    void list() const {
        if (stock.empty()) {
            std::cout << "Inventory is empty.\n";
            return;
        }

        std::cout << std::left << std::setw(20) << "Item"
                  << std::setw(10) << "Qty"
                  << std::setw(10) << "Price" << "\n";
        std::cout << std::string(40, '-') << "\n";

        for (const auto& [name, item] : stock) {
            std::cout << std::left << std::setw(20) << name
                      << std::setw(10) << item.quantity
                      << "$" << std::fixed << std::setprecision(2) << item.price
                      << "\n";
        }
    }

private:
    std::map<std::string, Item> stock;
};

void printHelp() {
    std::cout <<
        "Available commands:\n"
        "  ADD <item> <quantity> <price>   Add/restock items\n"
        "  SELL <item> <quantity>          Sell items\n"
        "  UPDATEPRIC <item> <price>      Update the price of an item\n"
        "  LISt                            Show current inventory\n"
        "  HELP                            Show this help message\n"
        "  QUIT / EXIT                     Exit the program\n";
}

int main() {
    Inventory inventory;
    std::string line;

    std::cout << "Store Inventory Manager\n";
    printHelp();
    std::cout << "\n> ";

    while (std::getline(std::cin, line)) {
        std::istringstream iss(line);
        std::string command;
        iss >> command;

        for (auto& c : command) c = static_cast<char>(toupper(c));

        if (command.empty()) {
            // skip blank lines
        } else if (command == "ADD") {
            std::string name;
            int quantity;
            double price;
            if (iss >> name >> quantity >> price) {
                inventory.add(name, quantity, price);
            } else {
                std::cout << "Usage: ADD <item> <quantity> <price>\n";
            }
        } else if (command == "SELL") {
            std::string name;
            int quantity;
            if (iss >> name >> quantity) {
                inventory.sell(name, quantity);
            } else {
                std::cout << "Usage: SELL <item> <quantity>\n";
            }
        } else if (command == "LIST") {
            inventory.list();
        } else if (command == "UPDATEPRICE") {
            std::string name;
            double price;
            if (iss >> name >> price) {
                inventory.updatePrice(name, price);
            } else {
                std::cout << "Usage: UPDATEPRICE <item> <price>\n";
            }
        } else if (command == "HELP") {
            printHelp();
        } else if (command == "QUIT" || command == "EXIT") {
            std::cout << "Goodbye.\n";
            break;
        } else {
            std::cout << "Unknown command: \"" << command << "\". Type HELP for a list of commands.\n";
        }

        std::cout << "\n> ";
    }

    return 0;
}
