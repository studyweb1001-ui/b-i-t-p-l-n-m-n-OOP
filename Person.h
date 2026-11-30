#pragma once
#include "ISerializable.h"
#include "Date.h"
#include <string>
#include <iostream>

class Person : public ISerializable {
protected:
    std::string id;
    std::string name;
    std::string phone;
    Date dob;

public:
    Person(std::string id, std::string name, std::string phone, Date dob)
        : id(std::move(id)), name(std::move(name)), phone(std::move(phone)), dob(dob) {}

    virtual ~Person() = default; // Bắt buộc có để tránh memory leak

    std::string getId() const { return id; }
    std::string getName() const { return name; }
    void setPhone(const std::string& p) { phone = p; }

    // Các phương thức thuần ảo thể hiện tính đa hình
    virtual void displayInfo() const = 0;
    virtual std::string getRole() const = 0;

    bool operator==(const Person& other) const {
        return this->id == other.id;
    }
};