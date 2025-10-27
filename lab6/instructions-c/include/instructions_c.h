#pragma once
#ifdef __cplusplus
extern "C" {
#endif

typedef void* InstructionHandle;

InstructionHandle create_start();
InstructionHandle create_finish();
InstructionHandle create_turn(const char* direction);
InstructionHandle create_ringroad(int exit_number);
InstructionHandle create_forward(double distance);
const char* get_instruction_description(InstructionHandle handle);
void delete_instruction(InstructionHandle handle);

#ifdef __cplusplus
}
#endif
