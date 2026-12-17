#include <iostream>
#include <string>
#include <limits>
#include <exception>

#include "SystemException.h"
#include "WasteManager.h"
using namespace std;

string readLine(const string& prompt) {
    cout << prompt;
    string value;
    getline(cin, value);
    return value;
}

int readInt(const string& prompt) {
    cout << prompt;
    int value;
    if (!(cin >> value)) {
        cin.clear();                                          
        cin.ignore(numeric_limits<streamsize>::max(), '\n');  
        throw SystemException("Invalid input. Please enter a whole number.");
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');      
    return value;
}

double readDouble(const string& prompt) {
    cout << prompt;
    double value;
    if (!(cin >> value)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        throw SystemException("Invalid input. Please enter a number.");
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    return value;
}

void addIngredientMenu(WasteManager& manager) {
    string articleCode = readLine("Article code: ");
    string name = readLine("Name: ");
    string category = readLine("Category: ");
    double stockQuantity = readDouble("Stock quantity: ");
    string unit = readLine("Unit (kg, L, pcs): ");
    double purchasePrice = readDouble("Purchase price: ");
    string deliveryDate = readLine("Delivery date (YYYY-MM-DD): ");
    string expirationDate = readLine("Expiration date (YYYY-MM-DD): ");

    Ingredient ingredient(articleCode, name, stockQuantity, unit, purchasePrice, deliveryDate, expirationDate, category);
    manager.addIngredient(ingredient);

    cout << "Ingredient added successfully.\n";
}

void registerWasteMenu(WasteManager& manager) {
    string dateAndTime = readLine("Date and time (YYYY-MM-DD HH:MM): ");
    double wasteQuantity = readDouble("Waste quantity: ");
    string responsiblePerson = readLine("Responsible person: ");
    string ingredientArticleCode = readLine("Ingredient article code: ");

    cout << "Reason:\n";
    cout << "1. Expired\n";
    cout << "2. StorageDamage\n";
    cout << "3. KitchenError\n";
    cout << "4. BrokenEquipment\n";
    int reasonChoice = readInt("Choose reason: ");

    WasteReason reason;

    if (reasonChoice == 1) {
        reason = WasteReason::Expired;
    }
    else if (reasonChoice == 2) {
        reason = WasteReason::StorageDamage;
    }
    else if (reasonChoice == 3) {
        reason = WasteReason::KitchenError;
    }
    else if (reasonChoice == 4) {
        reason = WasteReason::BrokenEquipment;
    }
    else {
        throw SystemException("Invalid reason choice.");
    }

    manager.registerWaste(dateAndTime, reason, wasteQuantity, responsiblePerson, ingredientArticleCode);

    cout << "Waste registered successfully.\n";
}

void showExpiringMenu(WasteManager& manager) {
    string currentDate = readLine("Current date and time (YYYY-MM-DD HH:MM): ");
    int hours = readInt("Hours (24 or 48): ");

    manager.printExpiringIngredients(currentDate, hours);
}

void showExpiredMenu(WasteManager& manager) {
    string currentDate = readLine("Current date and time (YYYY-MM-DD HH:MM): ");

    manager.printExpiredIngredients(currentDate);
}

void showLossesForPeriodMenu(WasteManager& manager) {
    string startDate = readLine("Start date (YYYY-MM-DD): ");
    string endDate = readLine("End date (YYYY-MM-DD): ");

    double losses = manager.getLossesForPeriod(startDate, endDate);
    cout << "Losses for the selected period: " << losses << endl;
}

void saveMenu(WasteManager& manager) {
    string ingredientsFile = readLine("Ingredients CSV file: ");
    string wasteFile = readLine("Waste records CSV file: ");

    manager.saveToCSV(ingredientsFile, wasteFile);

    cout << "Data saved successfully.\n";
}

void loadMenu(WasteManager& manager) {
    string ingredientsFile = readLine("Ingredients CSV file: ");
    string wasteFile = readLine("Waste records CSV file: ");

    manager.loadFromCSV(ingredientsFile, wasteFile);

    cout << "Data loaded successfully.\n";
}

void showIngredientsMenu(const WasteManager& manager) {
    const vector<Ingredient>& storage = manager.getStorage();

    if (storage.empty()) {
        cout << "The storage is empty.\n";
        return;
    }

    cout << "\n--- Storage ---\n";
    for (const Ingredient& ingredient : storage) {
        cout << ingredient.getArticleCode() << " | "
            << ingredient.getName() << " | "
            << ingredient.getCategory() << " | "
            << ingredient.getStockQuantity() << " " << ingredient.getUnit() << " | "
            << "price: " << ingredient.getPurchasePrice() << " | "
            << "delivered: " << ingredient.getDeliveryDate() << " | "
            << "expires: " << ingredient.getExpirationDate() << endl;
    }
}

void showWasteRecordsMenu(const WasteManager& manager) {
    const vector<WasteRecord>& records = manager.getWasteRecords();

    if (records.empty()) {
        cout << "No waste records available.\n";
        return;
    }

    cout << "\n--- Waste records ---\n";
    for (const WasteRecord& record : records) {
        cout << "----------------------------\n";
        cout << record;
    }
    cout << "----------------------------\n";
}


int main() {
    WasteManager manager;
    int choice = 0;

    while (choice != 12) {
        cout << "\n--- Restaurant Waste Management System ---\n";
        cout << "1. Add ingredient\n";
        cout << "2. Register waste\n";
        cout << "3. Show expiring ingredients\n";
        cout << "4. Show expired ingredients\n";
        cout << "5. Show losses by reason\n";
        cout << "6. Show losses by category\n";
        cout << "7. Show losses for period\n";
        cout << "8. Save data to CSV\n";
        cout << "9. Load data from CSV\n";
        cout << "10. Show all ingredients (storage)\n";
        cout << "11. Show all waste records\n";
        cout << "12. Exit\n";

        try {
            choice = readInt("Choose an option: ");

            if (choice == 1) {
                addIngredientMenu(manager);
            }
            else if (choice == 2) {
                registerWasteMenu(manager);
            }
            else if (choice == 3) {
                showExpiringMenu(manager);
            }
            else if (choice == 4) {
                showExpiredMenu(manager);
            }
            else if (choice == 5) {
                manager.printLossesByReason();
            }
            else if (choice == 6) {
                manager.printLossesByCategory();
            }
            else if (choice == 7) {
                showLossesForPeriodMenu(manager);
            }
            else if (choice == 8) {
                saveMenu(manager);
            }
            else if (choice == 9) {
                loadMenu(manager);
            }
            else if (choice == 10) {
                showIngredientsMenu(manager);
            }
            else if (choice == 11) {
                showWasteRecordsMenu(manager);
            }
            else if (choice == 12) {
                cout << "Goodbye!\n";
            }
            else {
                cout << "Invalid option.\n";
            }
        }
        catch (const SystemException& e) {
            cout << "Error: " << e.what() << endl;
        }
        catch (const exception& e) {
            cout << "Unexpected error: " << e.what() << endl;
        }

        if (cin.eof()) {
            break;
        }
    }

    return 0;
}
