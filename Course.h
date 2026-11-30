#pragma once
#include "ISerializable.h"
#include "Teacher.h"
#include <iostream>
#include <sstream>
#include <string>

class Course : public ISerializable {
private:
    std::string courseId;
    std::string courseName;
    int credits = 0;
    Teacher* instructor = nullptr; // Association: không sở hữu vòng đời của Teacher

public:
    Course() = default;
    Course(std::string id, std::string name, int credits, Teacher* instructor = nullptr)
        : courseId(std::move(id)), courseName(std::move(name)),
          credits(credits > 0 ? credits : 1), instructor(instructor) {}

    std::string getId() const { return courseId; }
    std::string getName() const { return courseName; }
    int getCredits() const { return credits; }
    void assignTeacher(Teacher* t) { instructor = t; }

    void displayInfo() const {
        std::cout << "[Mon hoc] Ma: " << courseId
                  << " | Ten: " << courseName
                  << " | Tin chi: " << credits
                  << " | GV phu trach: " << (instructor ? instructor->getName() : "Chua phan cong") << "\n";
    }

    std::string toFileString() const override {
        std::ostringstream oss;
        oss << "COURSE|" << courseId << "|" << courseName << "|" << credits << "|"
            << (instructor ? instructor->getId() : "NONE");
        return oss.str();
    }

    bool operator==(const Course& other) const {
        return courseId == other.courseId;
    }

    friend std::ostream& operator<<(std::ostream& os, const Course& c) {
        os << c.courseId << " - " << c.courseName << " (" << c.credits << " TC)";
        return os;
    }
};