#pragma once
#include "instruction.hpp"

class Start : public Instruction {
public:
    std::string getDescription() const override;
};
