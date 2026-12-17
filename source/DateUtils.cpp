#include "DateUtils.h"
#include "SystemException.h"

#include <string>
#include <ctime>
using namespace std;

time_t parseDateTime(const string& value) {
    if (value.size() != 16 || value[4] != '-' || value[7] != '-' || value[10] != ' ' || value[13] != ':') {
        throw SystemException("Invalid date and time format. Use YYYY-MM-DD HH:MM.");
    }

    for (size_t i = 0; i < value.size(); ++i) {
        if (i == 4 || i == 7 || i == 10 || i == 13) {
            continue;
        }

        if (value[i] < '0' || value[i] > '9') {
            throw SystemException("Date and time must contain digits in the expected positions.");
        }
    }

    int year = stoi(value.substr(0, 4));
    int month = stoi(value.substr(5, 2));
    int day = stoi(value.substr(8, 2));
    int hour = stoi(value.substr(11, 2));
    int minute = stoi(value.substr(14, 2));

    if (year < 1900 || month < 1 || month > 12 || day < 1 || day > 31 || hour < 0 || hour > 23 || minute < 0 || minute > 59) {
        throw SystemException("Invalid date or time values.");
    }

    tm dateTime{};

    dateTime.tm_year = year - 1900;
    dateTime.tm_mon = month - 1;
    dateTime.tm_mday = day;
    dateTime.tm_hour = hour;
    dateTime.tm_min = minute;
    dateTime.tm_sec = 0;
    dateTime.tm_isdst = -1;

    time_t result = mktime(&dateTime);

    if (result == static_cast<time_t>(-1)) {
        throw SystemException("Cannot convert date and time.");
    }

    if (dateTime.tm_year != year - 1900 || dateTime.tm_mon != month - 1 || dateTime.tm_mday != day || dateTime.tm_hour != hour || dateTime.tm_min != minute) {
        throw SystemException("The date or local time does not exist.");
    }

    return result;
}

void validateDate(const string& date) {
    try {
        if (date.size() != 10) {
            throw SystemException("wrong length");
        }
        parseDateTime(date + " 00:00");
    }
    catch (const SystemException&) {
        throw SystemException("Invalid date '" + date + "'. Use YYYY-MM-DD");
    }
}
