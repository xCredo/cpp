#pragma once
#include "instruction.hpp"

class Finish : public Instruction {
public:
    std::string getDescription() const override;
};
