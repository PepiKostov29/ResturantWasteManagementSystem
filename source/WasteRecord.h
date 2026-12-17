#pragma once

#include <string>
#include <ostream>

enum class WasteReason {
    Expired,
    StorageDamage,
    KitchenError,
    BrokenEquipment
};

class WasteRecord {
private:
    std::string dateAndTime;
    std::string responsiblePerson;
    std::string ingredientArticleCode;
    double wasteQuantity;
    double loss;
    double unitPrice;
    WasteReason reason;

public:
    WasteRecord();
    WasteRecord(const std::string& dateAndTime, WasteReason reason, double wasteQuantity, const std::string& responsiblePerson, double unitPrice, const std::string& ingredientArticleCode);

    std::string getDateAndTime() const;
    std::string getReason() const;          
    double getWasteQuantity() const;
    double getLoss() const;
    double getUnitPrice() const;
    std::string getResponsiblePerson() const;
    std::string getIngredientArticleCode() const;

    void setDateAndTime(const std::string& dT);
    void setReason(WasteReason r);
    void setWasteQuantity(double wQ);
    void setUnitPrice(double uP);
    void setResponsiblePerson(const std::string& rP);
    void setIngredientArticleCode(const std::string& iAC);

    friend std::ostream& operator<<(std::ostream& os, const WasteRecord& record);
};
