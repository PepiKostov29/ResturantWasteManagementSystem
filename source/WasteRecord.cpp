#include "WasteRecord.h"
#include "SystemException.h"
#include "DateUtils.h"

#include <iostream>
using namespace std;

WasteRecord::WasteRecord(const string& dateAndTime, WasteReason reason, double wasteQuantity, const string& responsiblePerson, double unitPrice, const string& ingredientArticleCode) {
    setDateAndTime(dateAndTime);
    setReason(reason);
    setWasteQuantity(wasteQuantity);
    setUnitPrice(unitPrice);
    setResponsiblePerson(responsiblePerson);
    setIngredientArticleCode(ingredientArticleCode);
    this->loss = wasteQuantity * unitPrice;
}

WasteRecord::WasteRecord() : dateAndTime(""), responsiblePerson(""), ingredientArticleCode(""), wasteQuantity(0.0), loss(0.0), unitPrice(0.0), reason(WasteReason::Expired) {}


string WasteRecord::getDateAndTime() const {
    return dateAndTime;
}

string WasteRecord::getReason() const {
    switch (reason) {
    case WasteReason::Expired:
        return "Expired";
    case WasteReason::StorageDamage:
        return "StorageDamage";
    case WasteReason::KitchenError:
        return "KitchenError";
    case WasteReason::BrokenEquipment:
        return "BrokenEquipment";
    default:
        return "UnknownReason";
    }
}

double WasteRecord::getWasteQuantity() const {
    return wasteQuantity;
}
double WasteRecord::getLoss() const {
    return loss;
}
double WasteRecord::getUnitPrice() const {
    return unitPrice;
}
string WasteRecord::getResponsiblePerson() const {
    return responsiblePerson;
}
string WasteRecord::getIngredientArticleCode() const {
    return ingredientArticleCode;
}


void WasteRecord::setDateAndTime(const string& dT) {
    if (dT.empty()) {
        throw SystemException("Date and time cannot be empty.");
    }
    parseDateTime(dT);   
    dateAndTime = dT;
}

void WasteRecord::setReason(WasteReason r) {
    reason = r;
}

void WasteRecord::setWasteQuantity(double wQ) {
    if (wQ <= 0) {
        throw SystemException("Waste quantity must be greater than zero.");
    }
    wasteQuantity = wQ;
}

void WasteRecord::setUnitPrice(double uP) {
    if (uP < 0) {
        throw SystemException("Unit price cannot be negative.");
    }
    unitPrice = uP;
}

void WasteRecord::setResponsiblePerson(const string& rP) {
    if (rP.empty()) {
        throw SystemException("Responsible person cannot be empty.");
    }
    responsiblePerson = rP;
}

void WasteRecord::setIngredientArticleCode(const string& iAC) {
    if (iAC.empty()) {
        throw SystemException("Ingredient article code cannot be empty.");
    }
    ingredientArticleCode = iAC;
}


ostream& operator<<(ostream& os, const WasteRecord& record) {
    os << "Date and Time: " << record.dateAndTime << endl;
    os << "Reason: " << record.getReason() << endl;
    os << "Waste Quantity: " << record.wasteQuantity << endl;
    os << "Loss: " << record.loss << endl;
    os << "Responsible Person: " << record.responsiblePerson << endl;
    os << "Ingredient Article Code: " << record.ingredientArticleCode << endl;
    os << "Unit Price: " << record.unitPrice << endl;
    return os;
}
