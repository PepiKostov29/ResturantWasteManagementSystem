#include "WasteManager.h"
#include "SystemException.h"
#include "DateUtils.h"

#include <iostream>
#include <fstream>
#include <sstream>
using namespace std;

WasteManager::WasteManager() : totalLoss(0.0) {}

WasteManager::WasteManager(const vector<Ingredient>& initialStorage, const vector<WasteRecord>& initialRecords)
    : wasteRecords(initialRecords), storage(initialStorage), totalLoss(0.0) {
    for (const auto& record : wasteRecords) {
        totalLoss += record.getLoss();
    }
}


double WasteManager::getTotalLoss() const {
    return totalLoss;
}

const vector<Ingredient>& WasteManager::getStorage() const {
    return storage;
}

const vector<WasteRecord>& WasteManager::getWasteRecords() const {
    return wasteRecords;
}


void WasteManager::addWasteRecord(const WasteRecord& record) {
    wasteRecords.push_back(record);
}

void WasteManager::addIngredient(const Ingredient& ingredient) {
    if (findIngredientByArticleCode(ingredient.getArticleCode()) != nullptr) {
        throw SystemException("An ingredient with this article code already exists!");
    }
    storage.push_back(ingredient);
}

const Ingredient* WasteManager::findIngredientByArticleCode(const string& articleCode) const {
    for (const Ingredient& ingredient : storage) {
        if (ingredient.getArticleCode() == articleCode) {
            return &ingredient;
        }
    }
    return nullptr;
}


void WasteManager::registerWaste(const string& dateAndTime, WasteReason reason, double wasteQuantity, const string& responsiblePerson, const string& ingredientArticleCode) {
    if (wasteQuantity <= 0) {
        throw SystemException("Waste quantity must be greater than zero.");
    }
    for (Ingredient& ingredient : storage) {
        if (ingredient.getArticleCode() == ingredientArticleCode) {

            double unitPrice = ingredient.getPurchasePrice();
            WasteRecord record(dateAndTime, reason, wasteQuantity, responsiblePerson, unitPrice, ingredientArticleCode);
            ingredient.reduceStock(wasteQuantity);

            addWasteRecord(record);
            *this += record;
            return;
        }
    }
    throw SystemException("Ingredient with the given article code not found in storage.");
}

WasteManager& WasteManager::operator+=(const WasteRecord& record) {
    totalLoss += record.getLoss();
    return *this;
}


map<string, double> WasteManager::getLossesByReason() const {
    map<string, double> lossesByReason;
    for (const WasteRecord& record : wasteRecords) {
        lossesByReason[record.getReason()] += record.getLoss();
    }
    return lossesByReason;
}

map<string, double> WasteManager::getLossesByCategory() const {
    map<string, double> lossesByCategory;
    for (const WasteRecord& record : wasteRecords) {
        const Ingredient* ingredient = findIngredientByArticleCode(record.getIngredientArticleCode());
        if (ingredient != nullptr) {
            lossesByCategory[ingredient->getCategory()] += record.getLoss();
        }
    }
    return lossesByCategory;
}

double WasteManager::getLossesForPeriod(const string& startDate, const string& endDate) const {
    validateDate(startDate);   
    validateDate(endDate);
    if (startDate > endDate) {
        throw SystemException("Start date cannot be after end date.");
    }
    double sum = 0.0;
    for (const WasteRecord& record : wasteRecords) {
        string recordDate = record.getDateAndTime().substr(0, 10);
        if (recordDate >= startDate && recordDate <= endDate) {
            sum += record.getLoss();
        }
    }
    return sum;
}

void WasteManager::printLossesByReason() const {
    map<string, double> lossesByReason = getLossesByReason();
    if (lossesByReason.empty()) {
        cout << "No waste records available." << endl;
        return;
    }
    cout << "Losses by Reason:" << endl;
    for (const auto& pair : lossesByReason) {
        cout << pair.first << ": " << pair.second << endl;
    }
    cout << "Total loss: " << getTotalLoss() << endl;
}

void WasteManager::printLossesByCategory() const {
    map<string, double> lossesByCategory = getLossesByCategory();
    if (lossesByCategory.empty()) {
        cout << "No waste records available." << endl;
        return;
    }
    cout << "Losses by Category:" << endl;
    for (const auto& pair : lossesByCategory) {
        cout << pair.first << ": " << pair.second << endl;
    }
    cout << "Total loss: " << getTotalLoss() << endl;
}


void WasteManager::printExpiringIngredients(const string& currentDate, int hours) const {
    if (hours != 24 && hours != 48) {
        throw SystemException("Invalid hours. Enter 24 or 48.");
    }

    bool found = false;

    for (const Ingredient& ingredient : storage) {
        if (ingredient.isExpiringWithin(currentDate, hours)) {
            cout << "Ingredient: " << ingredient.getName() << ", Article Code: " << ingredient.getArticleCode() << ", Expiration Date: " << ingredient.getExpirationDate() << endl;
            found = true;
        }
    }
    if (!found) {
        cout << "No ingredients are expiring within the next " << hours << " hours." << endl;
    }
}

void WasteManager::printExpiredIngredients(const string& currentDate) const {
    bool found = false;
    for (const Ingredient& ingredient : storage) {
        if (ingredient.isExpired(currentDate)) {
            cout << "Ingredient: " << ingredient.getName() << ", Article Code: " << ingredient.getArticleCode() << ", Expiration Date: " << ingredient.getExpirationDate() << endl;
            found = true;
        }
    }
    if (!found) {
        cout << "No expired ingredients found." << endl;
    }
}


WasteReason WasteManager::parseWasteReason(const string& reasonStr) const {
    if (reasonStr == "Expired") {
        return WasteReason::Expired;
    }
    else if (reasonStr == "StorageDamage") {
        return WasteReason::StorageDamage;
    }
    else if (reasonStr == "KitchenError") {
        return WasteReason::KitchenError;
    }
    else if (reasonStr == "BrokenEquipment") {
        return WasteReason::BrokenEquipment;
    }
    else {
        throw SystemException("Invalid waste reason: " + reasonStr);
    }
}

void WasteManager::saveToCSV(const string& ingredientsFile, const string& wasteFile) const {
    ofstream ingredientsCSV;
    ingredientsCSV.open(ingredientsFile);
    if (ingredientsCSV.is_open()) {
        ingredientsCSV << "Article Code,Name,Stock Quantity,Unit,Purchase Price,Delivery Date,Expiration Date,Category" << endl;
        for (const Ingredient& ingredient : storage) {
            ingredientsCSV << ingredient.getArticleCode() << ","
                << ingredient.getName() << ","
                << ingredient.getStockQuantity() << ","
                << ingredient.getUnit() << ","
                << ingredient.getPurchasePrice() << ","
                << ingredient.getDeliveryDate() << ","
                << ingredient.getExpirationDate() << ","
                << ingredient.getCategory() << endl;
        }
        ingredientsCSV.close();
    }
    else {
        throw SystemException("Failed to open ingredients CSV file for writing.");
    }

    ofstream wasteCSV;
    wasteCSV.open(wasteFile);
    if (wasteCSV.is_open()) {
        wasteCSV << "Date and Time,Reason,Waste Quantity,Loss,Responsible Person,Ingredient Article Code,Unit Price" << endl;
        for (const WasteRecord& record : wasteRecords) {
            wasteCSV << record.getDateAndTime() << ","
                << record.getReason() << ","
                << record.getWasteQuantity() << ","
                << record.getLoss() << ","
                << record.getResponsiblePerson() << ","
                << record.getIngredientArticleCode() << ","
                << record.getUnitPrice() << endl;
        }
        wasteCSV.close();
    }
    else {
        throw SystemException("Failed to open waste CSV file for writing.");
    }
}

void WasteManager::loadFromCSV(const string& ingredientsFile, const string& wasteFile) {
    storage.clear();
    wasteRecords.clear();
    totalLoss = 0.0;

    ifstream ingredientsCSV;
    ingredientsCSV.open(ingredientsFile);
    if (ingredientsCSV.is_open()) {
        string header;
        getline(ingredientsCSV, header);

        string line;
        while (getline(ingredientsCSV, line)) {
            stringstream ss(line);
            string articleCode, name, unit, deliveryDate, expirationDate, category;
            double stockQuantity, purchasePrice;
            getline(ss, articleCode, ',');
            getline(ss, name, ',');
            ss >> stockQuantity;
            ss.ignore();
            getline(ss, unit, ',');
            ss >> purchasePrice;
            ss.ignore();
            getline(ss, deliveryDate, ',');
            getline(ss, expirationDate, ',');
            getline(ss, category, ',');

            if (findIngredientByArticleCode(articleCode) != nullptr) {
                throw SystemException("Duplicate article code found in file: " + articleCode);
            }

            Ingredient ingredient(articleCode, name, stockQuantity, unit, purchasePrice, deliveryDate, expirationDate, category);

            storage.push_back(ingredient);
        }
        ingredientsCSV.close();
    }
    else {
        throw SystemException("Failed to open ingredients CSV file for reading.");
    }

    ifstream wasteCSV;
    wasteCSV.open(wasteFile);
    if (wasteCSV.is_open()) {
        string header;
        getline(wasteCSV, header);

        string line;
        while (getline(wasteCSV, line)) {
            stringstream ss(line);
            string dateAndTime, reasonStr, responsiblePerson, ingredientArticleCode;
            double wasteQuantity, loss, unitPrice;
            getline(ss, dateAndTime, ',');
            getline(ss, reasonStr, ',');
            ss >> wasteQuantity;
            ss.ignore();
            ss >> loss;
            ss.ignore();
            getline(ss, responsiblePerson, ',');
            getline(ss, ingredientArticleCode, ',');
            ss >> unitPrice;

            WasteReason reason = parseWasteReason(reasonStr);
            WasteRecord record(dateAndTime, reason, wasteQuantity, responsiblePerson, unitPrice, ingredientArticleCode);
            wasteRecords.push_back(record);
            *this += record;
        }
        wasteCSV.close();
    }
    else {
        throw SystemException("Failed to open waste CSV file for reading.");
    }
}
