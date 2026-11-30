#pragma once
#include "Student.h"
#include "Teacher.h"
#include "AdminStaff.h"
#include "Course.h"
#include "Classroom.h"
#include "Grade.h"
#include <vector>
#include <unordered_map>
#include <memory>
#include <fstream>
#include <sstream>
#include <algorithm>
#include <iostream>

class SchoolManager {
private:
    std::vector<std::unique_ptr<Person>> members;
    std::unordered_map<std::string, Course> courses;
    std::unordered_map<std::string, Classroom> classrooms;
    std::vector<Grade> grades;

public:
    // --- Quản lý thành viên ---
    bool addMember(std::unique_ptr<Person> p) {
        auto it = std::find_if(members.begin(), members.end(),
            [&](const std::unique_ptr<Person>& existing) {
                return existing->getId() == p->getId();
            });
        if (it != members.end()) return false;
        members.push_back(std::move(p));
        return true;
    }

    Student* findStudentById(const std::string& id) const {
        for (const auto& m : members) {
            if (m->getId() == id) {
                if (auto* s = dynamic_cast<Student*>(m.get())) return s;
            }
        }
        return nullptr;
    }

    Teacher* findTeacherById(const std::string& id) const {
        for (const auto& m : members) {
            if (m->getId() == id) {
                if (auto* t = dynamic_cast<Teacher*>(m.get())) return t;
            }
        }
        return nullptr;
    }

    void displayAllMembers() const {
        if (members.empty()) { std::cout << "Danh sach thanh vien trong.\n"; return; }
        for (const auto& m : members) m->displayInfo();
    }

    void displayStudentsSortedByGpa() const {
        std::vector<Student*> list;
        for (const auto& m : members) {
            if (auto* s = dynamic_cast<Student*>(m.get())) list.push_back(s);
        }
        if (list.empty()) { std::cout << "Chua co sinh vien nao.\n"; return; }

        // Sắp xếp giảm dần bằng operator< của Student
        std::sort(list.begin(), list.end(), [](const Student* a, const Student* b) {
            return *b < *a;
        });
        for (const auto* s : list) s->displayInfo();
    }

    double calculateTotalSalary() const {
        double total = 0;
        for (const auto& m : members) {
            if (auto* staff = dynamic_cast<Staff*>(m.get())) {
                total += staff->calculateSalary();
            }
        }
        return total;
    }

    // --- Quản lý Môn học ---
    bool addCourse(const std::string& id, const std::string& name, int credits, const std::string& teacherId) {
        if (courses.count(id)) return false;
        Teacher* t = teacherId.empty() ? nullptr : findTeacherById(teacherId);
        courses[id] = Course(id, name, credits, t);
        return true;
    }

    void displayAllCourses() const {
        if (courses.empty()) { std::cout << "Chua co mon hoc nao.\n"; return; }
        for (const auto& [id, course] : courses) course.displayInfo();
    }

    // --- Quản lý Lớp học ---
    bool addClassroom(const std::string& roomId, int capacity) {
        if (classrooms.count(roomId)) return false;
        classrooms[roomId] = Classroom(roomId, capacity);
        return true;
    }

    bool enrollStudentToClassroom(const std::string& roomId, const std::string& studentId) {
        auto it = classrooms.find(roomId);
        Student* s = findStudentById(studentId);
        if (it == classrooms.end() || !s) return false;
        return it->second.addStudent(s);
    }

    void displayAllClassrooms() const {
        if (classrooms.empty()) { std::cout << "Chua co lop hoc nao.\n"; return; }
        for (const auto& [id, room] : classrooms) room.displayInfo();
    }

    // --- Quản lý Điểm ---
    bool addGrade(const std::string& studentId, const std::string& courseId, double mid, double fin) {
        if (!findStudentById(studentId) || !courses.count(courseId)) return false;
        grades.emplace_back(studentId, courseId, mid, fin);
        return true;
    }

    void displayAllGrades() const {
        if (grades.empty()) { std::cout << "Chua co du lieu diem.\n"; return; }
        for (const auto& g : grades) g.displayInfo();
    }

    // --- Đọc / Ghi File (Tương thích ngược với file school_data.txt cũ) ---
    bool saveToFile(const std::string& filename) const {
        std::ofstream out(filename);
        if (!out.is_open()) return false;

        for (const auto& m : members) out << m->toFileString() << "\n";
        for (const auto& [id, c] : courses) out << c.toFileString() << "\n";
        for (const auto& [id, r] : classrooms) out << r.toFileString() << "\n";
        for (const auto& g : grades) out << g.toFileString() << "\n";
        return true;
    }

    bool loadFromFile(const std::string& filename) {
        std::ifstream in(filename);
        if (!in.is_open()) return false;

        members.clear();
        courses.clear();
        classrooms.clear();
        grades.clear();

        std::string line;
        while (std::getline(in, line)) {
            if (line.empty()) continue;
            std::stringstream ss(line);
            std::string type;
            std::getline(ss, type, '|');

            if (type == "STUDENT" || type == "TEACHER" || type == "ADMIN") {
                std::string id, name, phone, dobStr;
                std::getline(ss, id, '|');
                std::getline(ss, name, '|');
                std::getline(ss, phone, '|');
                std::getline(ss, dobStr, '|');
                Date dob = Date::fromString(dobStr);

                if (type == "STUDENT") {
                    std::string major, gpaStr;
                    std::getline(ss, major, '|');
                    std::getline(ss, gpaStr, '|');
                    addMember(std::make_unique<Student>(id, name, phone, dob, major, std::stod(gpaStr)));
                } else if (type == "TEACHER") {
                    std::string dept, salaryStr, subject, hoursStr;
                    std::getline(ss, dept, '|');
                    std::getline(ss, salaryStr, '|');
                    std::getline(ss, subject, '|');
                    std::getline(ss, hoursStr, '|');
                    addMember(std::make_unique<Teacher>(
                        id, name, phone, dob, dept, std::stod(salaryStr), subject, std::stoi(hoursStr)));
                } else if (type == "ADMIN") {
                    std::string dept, salaryStr, pos, allowStr;
                    std::getline(ss, dept, '|');
                    std::getline(ss, salaryStr, '|');
                    std::getline(ss, pos, '|');
                    std::getline(ss, allowStr, '|');
                    addMember(std::make_unique<AdminStaff>(
                        id, name, phone, dob, dept, std::stod(salaryStr), pos, std::stod(allowStr)));
                }
            } else if (type == "COURSE") {
                std::string id, name, creditsStr, teacherId;
                std::getline(ss, id, '|');
                std::getline(ss, name, '|');
                std::getline(ss, creditsStr, '|');
                std::getline(ss, teacherId, '|');
                addCourse(id, name, std::stoi(creditsStr), teacherId == "NONE" ? "" : teacherId);
            } else if (type == "CLASSROOM") {
                std::string roomId, capStr, studentList;
                std::getline(ss, roomId, '|');
                std::getline(ss, capStr, '|');
                std::getline(ss, studentList, '|');
                addClassroom(roomId, std::stoi(capStr));
                if (studentList != "NONE" && !studentList.empty()) {
                    std::stringstream sss(studentList);
                    std::string sid;
                    while (std::getline(sss, sid, ',')) {
                        enrollStudentToClassroom(roomId, sid);
                    }
                }
            } else if (type == "GRADE") {
                std::string sId, cId, midStr, finStr;
                std::getline(ss, sId, '|');
                std::getline(ss, cId, '|');
                std::getline(ss, midStr, '|');
                std::getline(ss, finStr, '|');
                addGrade(sId, cId, std::stod(midStr), std::stod(finStr));
            }
        }
        return true;
    }
};