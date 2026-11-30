#pragma once
#include "Person.h"
#include <iomanip>

class Student : public Person {
private:
    std::string major;
    double gpa;

public:
    Student(std::string id, std::string name, std::string phone, Date dob,
            std::string major, double gpa)
        : Person(std::move(id), std::move(name), std::move(phone), dob),
          major(std::move(major)), gpa(0.0) {
        setGpa(gpa);
    }

    void setGpa(double g) {
        if (g >= 0.0 && g <= 4.0) gpa = g;
    }
    double getGpa() const { return gpa; }

    std::string getRole() const override { return "STUDENT"; }

    void displayInfo() const override {
        std::cout << "[Sinh vien] ID: " << id
                  << " | Ten: " << name
                  << " | NS: " << dob
                  << " | Nganh: " << major
                  << " | GPA: " << std::fixed << std::setprecision(2) << gpa << "\n";
    }

    std::string toFileString() const override {
        std::ostringstream oss;
        oss << "STUDENT|" << id << "|" << name << "|" << phone << "|"
            << dob.toString() << "|" << major << "|" << gpa;
        return oss.str();
    }

    bool operator<(const Student& other) const {
        return this->gpa < other.gpa;
    }
};