#include "instructions_c.h"
#include "finish.hpp"
#include "forward.hpp"
#include "ringroad.hpp"
#include "start.hpp"
#include "turn.hpp"

extern "C" {

InstructionHandle create_start() {
    return new Start();
}

InstructionHandle create_finish() {
    return new Finish();
}

InstructionHandle create_turn(const char* direction) {
    return new Turn(direction);
}

InstructionHandle create_ringroad(int exit_number) {
    return new Ringroad(exit_number);
}

InstructionHandle create_forward(double distance) {
    return new Forward(distance);
}

const char* get_instruction_description(InstructionHandle handle) {
    static std::string desc;
    Instruction* inst = static_cast<Instruction*>(handle);
    desc = inst->getDescription();
    return desc.c_str();
}

void delete_instruction(InstructionHandle handle) {
    delete static_cast<Instruction*>(handle);
}

}
