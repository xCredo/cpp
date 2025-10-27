#pragma once
#include "instruction.hpp"

class Forward : public Instruction {
    double distance;
public:
    Forward(double dist);
    std::string getDescription() const override;
};
