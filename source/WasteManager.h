#pragma once

#include <string>
#include <vector>
#include <map>

#include "Ingredient.h"
#include "WasteRecord.h"

class WasteManager {
private:
    std::vector<WasteRecord> wasteRecords;
    std::vector<Ingredient> storage;
    double totalLoss;

public:
    
    WasteManager();
    WasteManager(const std::vector<Ingredient>& initialStorage, const std::vector<WasteRecord>& initialRecords);

    double getTotalLoss() const;
    const std::vector<Ingredient>& getStorage() const;
    const std::vector<WasteRecord>& getWasteRecords() const;

    void addWasteRecord(const WasteRecord& record);
    void addIngredient(const Ingredient& ingredient);
    const Ingredient* findIngredientByArticleCode(const std::string& articleCode) const;

    void registerWaste(const std::string& dateAndTime, WasteReason reason, double wasteQuantity, const std::string& responsiblePerson, const std::string& ingredientArticleCode);

    WasteManager& operator+=(const WasteRecord& record);

    std::map<std::string, double> getLossesByReason() const;
    std::map<std::string, double> getLossesByCategory() const;
    double getLossesForPeriod(const std::string& startDate, const std::string& endDate) const;
    void printLossesByReason() const;
    void printLossesByCategory() const;

    void printExpiringIngredients(const std::string& currentDate, int hours) const;
    void printExpiredIngredients(const std::string& currentDate) const;

    WasteReason parseWasteReason(const std::string& reasonStr) const;
    void saveToCSV(const std::string& ingredientsFile, const std::string& wasteFile) const;
    void loadFromCSV(const std::string& ingredientsFile, const std::string& wasteFile);
};
