#include <iostream>
#include <vector>
#include <iomanip>
#include <limits>

struct Product {
    int id;
    std::string name;
    double price;
    int stock;
};

std::vector<Product> products = {
    {1, "Cola",      1.50, 5},
    {2, "Water",     1.00, 10},
    {3, "Chips",     1.20, 7},
    {4, "Chocolate", 1.80, 4},
    {5, "Juice",     1.30, 6}
};

// Utility: clear invalid input
void clearInput() {
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

void displayProducts() {
    std::cout << "\n===== Vending Machine =====\n";
    std::cout << std::left
              << std::setw(5)  << "ID"
              << std::setw(15) << "Item"
              << std::setw(8)  << "Price"
              << "Stock\n";
    std::cout << "-------------------------------\n";
    for (const auto& p : products) {
        std::cout << std::left
                  << std::setw(5)  << p.id
                  << std::setw(15) << p.name
                  << std::setw(8)  << std::fixed << std::setprecision(2) << p.price
                  << p.stock << "\n";
    }
    std::cout << "-------------------------------\n";
}

Product* findProductById(int id) {
    for (auto &p : products) {
        if (p.id == id) return &p;
    }
    return nullptr;
}

double insertMoney() {
    double total = 0.0;
    int choice;

    while (true) {
        std::cout << "\nInsert money:\n";
        std::cout << "1. £0.10\n";
        std::cout << "2. £0.20\n";
        std::cout << "3. £0.50\n";
        std::cout << "4. £1.00\n";
        std::cout << "5. £2.00\n";
        std::cout << "0. Done inserting\n";
        std::cout << "Current balance: £" << std::fixed << std::setprecision(2) << total << "\n";
        std::cout << "Choose an option: ";

        if (!(std::cin >> choice)) {
            std::cout << "Invalid input. Please enter a number.\n";
            clearInput();
            continue;
        }

        if (choice == 0) {
            clearInput();
            break;
        }

        switch (choice) {
            case 1: total += 0.10; break;
            case 2: total += 0.20; break;
            case 3: total += 0.50; break;
            case 4: total += 1.00; break;
            case 5: total += 2.00; break;
            default:
                std::cout << "Invalid option. Try again.\n";
                break;
        }
    }

    return total;
}

void purchaseProduct(double &balance) {
    if (balance <= 0.0) {
        std::cout << "No money inserted. Please insert money first.\n";
        return;
    }

    int id;
    std::cout << "\nEnter product ID to purchase: ";
    if (!(std::cin >> id)) {
        std::cout << "Invalid input.\n";
        clearInput();
        return;
    }

    Product* p = findProductById(id);
    if (!p) {
        std::cout << "Product not found.\n";
        return;
    }

    if (p->stock <= 0) {
        std::cout << "Sorry, " << p->name << " is out of stock.\n";
        return;
    }

    if (balance < p->price) {
        std::cout << "Insufficient balance. Price: £" << p->price
                  << ", Current balance: £" << balance << "\n";
        return;
    }

    // Complete purchase
    balance -= p->price;
    p->stock--;

    std::cout << "Dispensing " << p->name << "...\n";
    std::cout << "Remaining balance: £" << std::fixed << std::setprecision(2) << balance << "\n";
}

void returnChange(double &balance) {
    if (balance > 0.0) {
        std::cout << "Returning change: £" << std::fixed << std::setprecision(2) << balance << "\n";
        balance = 0.0;
    } else {
        std::cout << "No balance to return.\n";
    }
}

void printMainMenu(double balance) {
    std::cout << "\n===== Main Menu =====\n";
    std::cout << "Current balance: £" << std::fixed << std::setprecision(2) << balance << "\n";
    std::cout << "1. Display products\n";
    std::cout << "2. Insert money\n";
    std::cout << "3. Buy product\n";
    std::cout << "4. Return change and reset\n";
    std::cout << "0. Exit\n";
    std::cout << "Choose an option: ";
}

int main() {
    double balance = 0.0;
    int choice;

    while (true) {
        printMainMenu(balance);
        if (!(std::cin >> choice)) {
            std::cout << "Invalid input. Please enter a number.\n";
            clearInput();
            continue;
        }
        clearInput();

        switch (choice) {
            case 1:
                displayProducts();
                break;
            case 2:
                balance += insertMoney();
                break;
            case 3:
                displayProducts();
                purchaseProduct(balance);
                break;
            case 4:
                returnChange(balance);
                break;
            case 0:
                returnChange(balance);
                std::cout << "Thank you for using the vending machine.\n";
                return 0;
            default:
                std::cout << "Invalid option. Try again.\n";
                break;
        }
    }

    return 0;
}
