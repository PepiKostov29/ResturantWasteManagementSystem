#pragma once
#include <string>
#include <ctime>

time_t parseDateTime(const std::string& value);

void validateDate(const std::string& date);
