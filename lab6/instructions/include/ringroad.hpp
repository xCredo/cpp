#pragma once
#include "instruction.hpp"

class Ringroad : public Instruction {
    int exitNumber;
public:
    Ringroad(int exit);
    std::string getDescription() const override;
};
