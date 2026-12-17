#pragma once
#include <string>

class Ingredient {
private:
    std::string articleCode;
    std::string name;
    std::string unit;
    std::string deliveryDate;
    std::string expirationDate;
    std::string category;
    double stockQuantity;
    double purchasePrice;

public:
    Ingredient();
    Ingredient(const std::string& articleCode, const std::string& name, double stockQuantity, const std::string& unit, double purchasePrice, const std::string& deliveryDate, const std::string& expirationDate, const std::string& category);


    std::string getArticleCode() const;
    std::string getName() const;
    double getStockQuantity() const;
    std::string getUnit() const;
    double getPurchasePrice() const;
    std::string getDeliveryDate() const;
    std::string getExpirationDate() const;
    std::string getCategory() const;

    void setArticleCode(const std::string& aC);
    void setName(const std::string& n);
    void setStockQuantity(double sQ);
    void setUnit(const std::string& u);
    void setPurchasePrice(double pP);
    void setDeliveryDate(const std::string& dD);
    void setExpirationDate(const std::string& eD);
    void setCategory(const std::string& c);

    void reduceStock(double quantity);

    bool isExpired(const std::string& currentDateTime) const;
    bool isExpiringWithin(const std::string& currentDateTime, int hours) const;
};
