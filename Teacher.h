#pragma once
#include "Staff.h"
#include <iomanip>

class Teacher : public Staff {
private:
    std::string subject;
    int teachingHours;

public:
    Teacher(std::string id, std::string name, std::string phone, Date dob,
            std::string department, double baseSalary, std::string subject, int hours)
        : Staff(std::move(id), std::move(name), std::move(phone), dob,
                std::move(department), baseSalary),
          subject(std::move(subject)), teachingHours(hours > 0 ? hours : 0) {}

    double calculateSalary() const override {
        return baseSalary + (teachingHours * 200000.0);
    }

    std::string getRole() const override { return "TEACHER"; }

    void displayInfo() const override {
        std::cout << "[Giang vien] ID: " << id
                  << " | Ten: " << name
                  << " | Khoa: " << department
                  << " | Mon: " << subject
                  << " | Luong: " << std::fixed << std::setprecision(0) << calculateSalary() << " VND\n";
    }

    std::string toFileString() const override {
        std::ostringstream oss;
        oss << "TEACHER|" << id << "|" << name << "|" << phone << "|"
            << dob.toString() << "|" << department << "|"
            << std::fixed << std::setprecision(0) << baseSalary << "|"
            << subject << "|" << teachingHours;
        return oss.str();
    }
};