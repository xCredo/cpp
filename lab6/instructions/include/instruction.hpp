#pragma once
#include <string>

class Instruction {
public:
    virtual ~Instruction() = default;
    virtual std::string getDescription() const = 0;
};
