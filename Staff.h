#pragma once
#include "Person.h"

class Staff : public Person {
protected:
    std::string department;
    double baseSalary;

public:
    Staff(std::string id, std::string name, std::string phone, Date dob,
          std::string department, double baseSalary)
        : Person(std::move(id), std::move(name), std::move(phone), dob),
          department(std::move(department)), baseSalary(baseSalary > 0 ? baseSalary : 0) {}

    virtual double calculateSalary() const = 0;
};