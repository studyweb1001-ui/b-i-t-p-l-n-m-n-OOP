#pragma once
#include <string>

class ISerializable {
public:
    virtual ~ISerializable() = default;
    virtual std::string toFileString() const = 0;
};