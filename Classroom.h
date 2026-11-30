#pragma once
#include "ISerializable.h"
#include "Student.h"
#include <vector>
#include <algorithm>
#include <iostream>
#include <sstream>

class Classroom : public ISerializable {
private:
    std::string roomId;
    int capacity = 0;
    std::vector<Student*> students; // Aggregation: sinh viên tồn tại độc lập với lớp học

public:
    Classroom() = default;
    Classroom(std::string id, int cap)
        : roomId(std::move(id)), capacity(cap > 0 ? cap : 30) {}

    std::string getId() const { return roomId; }

    bool addStudent(Student* s) {
        if (!s || static_cast<int>(students.size()) >= capacity) return false;
        auto it = std::find(students.begin(), students.end(), s);
        if (it != students.end()) return false; // Đã có trong lớp
        students.push_back(s);
        return true;
    }

    void displayInfo() const {
        std::cout << "[Lop hoc] Ma: " << roomId
                  << " | Si so: " << students.size() << "/" << capacity << "\n";
        for (const auto* s : students) {
            std::cout << "   - " << s->getId() << " | " << s->getName() << "\n";
        }
    }

    std::string toFileString() const override {
        std::ostringstream oss;
        oss << "CLASSROOM|" << roomId << "|" << capacity << "|";
        if (students.empty()) {
            oss << "NONE";
        } else {
            for (size_t i = 0; i < students.size(); ++i) {
                oss << students[i]->getId();
                if (i + 1 < students.size()) oss << ",";
            }
        }
        return oss.str();
    }
};