#pragma once
#include <iostream>
#include <sstream>
#include <iomanip>
#include <string>

class Date {
private:
    int day, month, year;

public:
    Date(int d = 1, int m = 1, int y = 2000) : day(d), month(m), year(y) {}

    std::string toString() const {
        std::ostringstream oss;
        oss << std::setfill('0') << std::setw(2) << day << "/"
            << std::setw(2) << month << "/" << year;
        return oss.str();
    }

    static Date fromString(const std::string& str) {
        int d = 1, m = 1, y = 2000;
        char sep1, sep2;
        std::istringstream iss(str);
        if (iss >> d >> sep1 >> m >> sep2 >> y) {
            return Date(d, m, y);
        }
        return Date();
    }

    bool operator==(const Date& other) const {
        return day == other.day && month == other.month && year == other.year;
    }

    bool operator<(const Date& other) const {
        if (year != other.year) return year < other.year;
        if (month != other.month) return month < other.month;
        return day < other.day;
    }

    friend std::ostream& operator<<(std::ostream& os, const Date& d) {
        os << d.toString();
        return os;
    }
};