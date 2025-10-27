#pragma once
#include "instruction.hpp"
#include <string>

class Turn : public Instruction {
    std::string direction;
public:
    Turn(const std::string& dir);
    std::string getDescription() const override;
};
