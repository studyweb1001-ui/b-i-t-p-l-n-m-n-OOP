#pragma once
#include "Staff.h"
#include <iomanip>
#include <sstream>

class AdminStaff : public Staff {
private:
    std::string position;
    double allowance;

public:
    AdminStaff(std::string id, std::string name, std::string phone, Date dob,
               std::string department, double baseSalary, std::string position, double allowance)
        : Staff(std::move(id), std::move(name), std::move(phone), dob,
                std::move(department), baseSalary),
          position(std::move(position)), allowance(allowance > 0 ? allowance : 0) {}

    double calculateSalary() const override {
        return baseSalary + allowance;
    }

    std::string getRole() const override { return "ADMIN"; }

    void displayInfo() const override {
        std::cout << "[Hanh chinh] ID: " << id
                  << " | Ten: " << name
                  << " | Phong: " << department
                  << " | Chuc vu: " << position
                  << " | Luong: " << std::fixed << std::setprecision(0) << calculateSalary() << " VND\n";
    }

    std::string toFileString() const override {
        std::ostringstream oss;
        oss << "ADMIN|" << id << "|" << name << "|" << phone << "|"
            << dob.toString() << "|" << department << "|"
            << std::fixed << std::setprecision(0) << baseSalary << "|"
            << position << "|" << allowance;
        return oss.str();
    }
};