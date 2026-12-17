#include "Ingredient.h"
#include "SystemException.h"
#include "DateUtils.h"

#include <ctime>
using namespace std;

Ingredient::Ingredient(const string& articleCode, const string& name, double stockQuantity, const string& unit, double purchasePrice, const string& deliveryDate, const string& expirationDate, const string& category) {
    setArticleCode(articleCode);
    setName(name);
    setStockQuantity(stockQuantity);
    setUnit(unit);
    setPurchasePrice(purchasePrice);
    setDeliveryDate(deliveryDate);
    setExpirationDate(expirationDate);
    setCategory(category);
}

Ingredient::Ingredient() : articleCode(""), name(""), unit(""), deliveryDate(""), expirationDate(""), category(""), stockQuantity(0.0), purchasePrice(0.0) {}


string Ingredient::getArticleCode() const {
    return articleCode;
}
string Ingredient::getName() const {
    return name;
}
double Ingredient::getStockQuantity() const {
    return stockQuantity;
}
string Ingredient::getUnit() const {
    return unit;
}
double Ingredient::getPurchasePrice() const {
    return purchasePrice;
}
string Ingredient::getDeliveryDate() const {
    return deliveryDate;
}
string Ingredient::getExpirationDate() const {
    return expirationDate;
}
string Ingredient::getCategory() const {
    return category;
}


void Ingredient::setArticleCode(const string& aC) {
    if (aC.empty()) {
        throw SystemException("Article code cannot be empty.");
    }
    articleCode = aC;
}

void Ingredient::setName(const string& n) {
    if (n.empty()) {
        throw SystemException("Name cannot be empty.");
    }
    name = n;
}

void Ingredient::setStockQuantity(double sQ) {
    if (sQ < 0) {
        throw SystemException("Stock quantity cannot be negative.");
    }
    stockQuantity = sQ;
}

void Ingredient::setUnit(const string& u) {
    if (u != "kg" && u != "L" && u != "pcs") {
        throw SystemException("Invalid unit. Allowed units are: kg, L, pcs.");
    }
    unit = u;
}

void Ingredient::setPurchasePrice(double pP) {
    if (pP < 0) {
        throw SystemException("Purchase price cannot be negative.");
    }
    purchasePrice = pP;
}

void Ingredient::setDeliveryDate(const string& dD) {
    if (dD.empty()) {
        throw SystemException("Delivery date cannot be empty.");
    }
    validateDate(dD);   
    deliveryDate = dD;
}

void Ingredient::setExpirationDate(const string& eD) {
    if (eD.empty()) {
        throw SystemException("Expiration date cannot be empty.");
    }
    validateDate(eD);   
    if (eD < deliveryDate) {
        throw SystemException("Expiration date cannot be earlier than delivery date.");
    }
    expirationDate = eD;
}

void Ingredient::setCategory(const string& c) {
    if (c.empty()) {
        throw SystemException("Category cannot be empty.");
    }
    category = c;
}


void Ingredient::reduceStock(double quantity) {
    if (quantity <= 0) {
        throw SystemException("Waste quantity must be greater than zero.");
    }
    if (quantity > stockQuantity) {
        throw SystemException("Not enough stock quantity available.");
    }
    stockQuantity -= quantity;
}

bool Ingredient::isExpired(const string& currentDateTime) const {
    time_t currentMoment = parseDateTime(currentDateTime);
    time_t expirationMoment = parseDateTime(expirationDate + " 23:59");

    return difftime(currentMoment, expirationMoment) >= 0;
}

bool Ingredient::isExpiringWithin(const string& currentDateTime, int hours) const {
    if (hours != 24 && hours != 48) {
        throw SystemException("Invalid hours. Enter 24 or 48.");
    }

    time_t currentMoment = parseDateTime(currentDateTime);
    time_t expirationMoment = parseDateTime(expirationDate + " 23:59");

    double secondsRemaining = difftime(expirationMoment, currentMoment);

    return secondsRemaining > 0 && secondsRemaining <= hours * 3600.0;
}
