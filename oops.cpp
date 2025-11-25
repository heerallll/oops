#include <iostream>
#include <string>
#include <vector>
#include <map>
#include <iomanip>

struct Expense {
    int id;
    std::string date;
    std::string category;
    double amount;
};

int main() {
    std::vector<Expense> expenses;
    int nextId = 1;

    while (true) {
        std::cout << "\n1) Add expense  2) List all  3) Totals by category  4) Exit\nChoose: ";
        int choice;
        if (!(std::cin >> choice)) { std::cin.clear(); std::cin.ignore(10000, '\n'); continue; }
        std::cin.ignore(10000, '\n');

        if (choice == 1) {
            Expense e;
            e.id = nextId++;
            std::cout << "Date (YYYY-MM-DD): ";
            std::getline(std::cin, e.date);
            std::cout << "Category: ";
            std::getline(std::cin, e.category);
            std::cout << "Amount: ";
            std::string amtS; std::getline(std::cin, amtS);
            try { e.amount = std::stod(amtS); } catch (...) { std::cout << "Invalid amount.\n"; continue; }
            expenses.push_back(e);
            std::cout << "Added (ID " << e.id << ").\n";
        }
        else if (choice == 2) {
            if (expenses.empty()) { std::cout << "No expenses.\n"; continue; }
            std::cout << std::left << std::setw(4) << "ID" << " "
                      << std::setw(12) << "Date" << " "
                      << std::setw(12) << "Category" << " "
                      << std::setw(8) << "Amount" << "\n";
            for (auto &e : expenses) {
                std::cout << std::left << std::setw(4) << e.id << " "
                          << std::setw(12) << e.date << " "
                          << std::setw(12) << e.category << " "
                          << std::right << std::setw(8) << std::fixed << std::setprecision(2) << e.amount << "\n";
            }
        }
        else if (choice == 3) {
            if (expenses.empty()) { std::cout << "No expenses.\n"; continue; }
            std::map<std::string,double> totals;
            for (auto &e : expenses) totals[e.category] += e.amount;
            for (auto &kv : totals) {
                std::cout << std::left << std::setw(12) << kv.first << " : "
                          << std::right << std::fixed << std::setprecision(2) << kv.second << "\n";
            }
        }
        else if (choice == 4) break;
        else std::cout << "Invalid choice.\n";
    }

    return 0;
}
