#pragma once
#include "ISerializable.h"
#include <iostream>
#include <iomanip>
#include <sstream>
#include <string>

class Grade : public ISerializable {
private:
    std::string studentId;
    std::string courseId;
    double midterm = 0.0;
    double finalScore = 0.0;

public:
    Grade(std::string sId, std::string cId, double mid, double fin)
        : studentId(std::move(sId)), courseId(std::move(cId)) {
        setMidterm(mid);
        setFinalScore(fin);
    }

    void setMidterm(double m) { if (m >= 0.0 && m <= 10.0) midterm = m; }
    void setFinalScore(double f) { if (f >= 0.0 && f <= 10.0) finalScore = f; }

    std::string getStudentId() const { return studentId; }
    std::string getCourseId() const { return courseId; }

    double calculateTotal() const {
        return midterm * 0.4 + finalScore * 0.6;
    }

    std::string getLetterGrade() const {
        double total = calculateTotal();
        if (total >= 8.5) return "A";
        if (total >= 7.0) return "B";
        if (total >= 5.5) return "C";
        if (total >= 4.0) return "D";
        return "F";
    }

    void displayInfo() const {
        std::cout << "[Diem] SV: " << studentId
                  << " | Mon: " << courseId
                  << " | GK: " << std::fixed << std::setprecision(1) << midterm
                  << " | CK: " << finalScore
                  << " | Tong: " << std::setprecision(2) << calculateTotal()
                  << " (" << getLetterGrade() << ")\n";
    }

    std::string toFileString() const override {
        std::ostringstream oss;
        oss << "GRADE|" << studentId << "|" << courseId << "|" << midterm << "|" << finalScore;
        return oss.str();
    }

    bool operator<(const Grade& other) const {
        return this->calculateTotal() < other.calculateTotal();
    }
};