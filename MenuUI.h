#pragma once
#include "SchoolManager.h"
#include <iostream>
#include <iomanip>
#include <limits>
#include <string>

class MenuUI {
private:
    SchoolManager& manager;
    const std::string DATA_FILE = "school_data.txt";

    void clearInput() const {
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }

    bool checkNumericInput() const {
        if (!std::cin) {
            std::cin.clear();
            clearInput();
            std::cout << "-> Loi: Vui long nhap gia tri so hop le!\n";
            return false;
        }
        return true;
    }

    void handleAddStudent() {
        std::string id, name, phone, dobStr, major;
        double gpa;
        std::cout << "Ma SV: "; std::getline(std::cin, id);
        std::cout << "Ho ten: "; std::getline(std::cin, name);
        std::cout << "SDT: "; std::getline(std::cin, phone);
        std::cout << "Ngay sinh (dd/mm/yyyy): "; std::getline(std::cin, dobStr);
        std::cout << "Nganh hoc: "; std::getline(std::cin, major);
        std::cout << "GPA (0.0 - 4.0): "; std::cin >> gpa;
        if (!checkNumericInput()) return;
        clearInput();

        bool ok = manager.addMember(std::make_unique<Student>(id, name, phone, Date::fromString(dobStr), major, gpa));
        std::cout << (ok ? "-> Them sinh vien thanh cong!\n" : "-> Loi: Ma SV da ton tai!\n");
    }

    void handleAddTeacher() {
        std::string id, name, phone, dobStr, dept, subject;
        double baseSalary;
        int hours;
        std::cout << "Ma GV: "; std::getline(std::cin, id);
        std::cout << "Ho ten: "; std::getline(std::cin, name);
        std::cout << "SDT: "; std::getline(std::cin, phone);
        std::cout << "Ngay sinh (dd/mm/yyyy): "; std::getline(std::cin, dobStr);
        std::cout << "Khoa: "; std::getline(std::cin, dept);
        std::cout << "Luong co ban: "; std::cin >> baseSalary;
        if (!checkNumericInput()) return;
        clearInput();
        std::cout << "Mon giang day: "; std::getline(std::cin, subject);
        std::cout << "So gio day: "; std::cin >> hours;
        if (!checkNumericInput()) return;
        clearInput();

        bool ok = manager.addMember(std::make_unique<Teacher>(id, name, phone, Date::fromString(dobStr), dept, baseSalary, subject, hours));
        std::cout << (ok ? "-> Them giang vien thanh cong!\n" : "-> Loi: Ma GV da ton tai!\n");
    }

    void handleAddAdminStaff() {
        std::string id, name, phone, dobStr, dept, position;
        double baseSalary, allowance;
        std::cout << "Ma NV: "; std::getline(std::cin, id);
        std::cout << "Ho ten: "; std::getline(std::cin, name);
        std::cout << "SDT: "; std::getline(std::cin, phone);
        std::cout << "Ngay sinh (dd/mm/yyyy): "; std::getline(std::cin, dobStr);
        std::cout << "Phong ban: "; std::getline(std::cin, dept);
        std::cout << "Luong co ban: "; std::cin >> baseSalary;
        if (!checkNumericInput()) return;
        clearInput();
        std::cout << "Chuc vu: "; std::getline(std::cin, position);
        std::cout << "Phu cap: "; std::cin >> allowance;
        if (!checkNumericInput()) return;
        clearInput();

        bool ok = manager.addMember(std::make_unique<AdminStaff>(id, name, phone, Date::fromString(dobStr), dept, baseSalary, position, allowance));
        std::cout << (ok ? "-> Them nhan vien hanh chinh thanh cong!\n" : "-> Loi: Ma NV da ton tai!\n");
    }

    void handleAddCourse() {
        std::string id, name, teacherId;
        int credits;
        std::cout << "Ma mon hoc: "; std::getline(std::cin, id);
        std::cout << "Ten mon hoc: "; std::getline(std::cin, name);
        std::cout << "So tin chi: "; std::cin >> credits;
        if (!checkNumericInput()) return;
        clearInput();
        std::cout << "Ma GV phu trach (bo trong neu chua co): "; std::getline(std::cin, teacherId);

        bool ok = manager.addCourse(id, name, credits, teacherId);
        std::cout << (ok ? "-> Them mon hoc thanh cong!\n" : "-> Loi: Ma mon hoc da ton tai!\n");
    }

    void handleClassroomMenu() {
        int sub;
        std::cout << "1. Tao lop hoc moi | 2. Them SV vao lop | 3. Xem danh sach lop: ";
        if (!(std::cin >> sub)) { std::cin.clear(); clearInput(); return; }
        clearInput();

        if (sub == 1) {
            std::string roomId; int cap;
            std::cout << "Ma lop: "; std::getline(std::cin, roomId);
            std::cout << "Si so toi da: "; std::cin >> cap;
            if (!checkNumericInput()) return;
            clearInput();
            std::cout << (manager.addClassroom(roomId, cap) ? "-> Tao lop thanh cong!\n" : "-> Loi: Ma lop da ton tai!\n");
        } else if (sub == 2) {
            std::string roomId, sId;
            std::cout << "Ma lop: "; std::getline(std::cin, roomId);
            std::cout << "Ma SV: "; std::getline(std::cin, sId);
            std::cout << (manager.enrollStudentToClassroom(roomId, sId) ? "-> Them SV vao lop thanh cong!\n" : "-> Loi: Kiem tra lai ma lop/ma SV hoac lop da day!\n");
        } else if (sub == 3) {
            manager.displayAllClassrooms();
        }
    }

    void handleAddGrade() {
        std::string sId, cId;
        double mid, fin;
        std::cout << "Ma SV: "; std::getline(std::cin, sId);
        std::cout << "Ma mon hoc: "; std::getline(std::cin, cId);
        std::cout << "Diem giua ky (0-10): "; std::cin >> mid;
        if (!checkNumericInput()) return;
        clearInput();
        std::cout << "Diem cuoi ky (0-10): "; std::cin >> fin;
        if (!checkNumericInput()) return;
        clearInput();

        bool ok = manager.addGrade(sId, cId, mid, fin);
        std::cout << (ok ? "-> Nhap diem thanh cong!\n" : "-> Loi: Khong tim thay ma SV hoac ma mon hoc!\n");
    }

public:
    explicit MenuUI(SchoolManager& mgr) : manager(mgr) {}

    void run() {
        int choice = -1;
        do {
            std::cout << "\n========= HE THONG QUAN LY TRUONG HOC =========\n"
                      << " 1. Them Sinh vien\n"
                      << " 2. Them Giang vien\n"
                      << " 3. Them Nhan vien hanh chinh\n"
                      << " 4. Hien thi tat ca thanh vien\n"
                      << " 5. Xep hang Sinh vien theo GPA (giam dan)\n"
                      << " 6. Tinh tong quy luong nhan su\n"
                      << " 7. Them Mon hoc / 8. Xem danh sach Mon hoc\n"
                      << " 9. Quan ly Lop hoc (Tao lop / Them SV / Xem)\n"
                      << "10. Nhap Diem      / 11. Xem bang Diem\n"
                      << "12. Luu du lieu    / 13. Tai du lieu tu file\n"
                      << " 0. Thoat\n"
                      << "Chon chuc nang: ";
            if (!(std::cin >> choice)) {
                std::cin.clear();
                clearInput();
                choice = -1;
                std::cout << "-> Loi: Vui long nhap so tu 0 den 13!\n";
                continue;
            }
            clearInput();

            switch (choice) {
                case 1: handleAddStudent(); break;
                case 2: handleAddTeacher(); break;
                case 3: handleAddAdminStaff(); break;
                case 4: manager.displayAllMembers(); break;
                case 5: manager.displayStudentsSortedByGpa(); break;
                case 6:
                    std::cout << "Tong quy luong: " << std::fixed << std::setprecision(0)
                              << manager.calculateTotalSalary() << " VND\n";
                    break;
                case 7: handleAddCourse(); break;
                case 8: manager.displayAllCourses(); break;
                case 9: handleClassroomMenu(); break;
                case 10: handleAddGrade(); break;
                case 11: manager.displayAllGrades(); break;
                case 12:
                    std::cout << (manager.saveToFile(DATA_FILE) ? "-> Luu file thanh cong!\n" : "-> Loi ghi file!\n");
                    break;
                case 13:
                    std::cout << (manager.loadFromFile(DATA_FILE) ? "-> Tai du lieu thanh cong!\n" : "-> Khong tim thay file!\n");
                    break;
                case 0: std::cout << "Tam biet!\n"; break;
                default: std::cout << "Lua chon khong hop le!\n";
            }
        } while (choice != 0);
    }
};