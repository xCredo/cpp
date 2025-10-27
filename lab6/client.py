import ctypes
import os

lib = ctypes.CDLL('./libinstructions_c.so')

lib.create_start.restype = ctypes.c_void_p
lib.create_finish.restype = ctypes.c_void_p
lib.create_turn.argtypes = [ctypes.c_char_p]
lib.create_turn.restype = ctypes.c_void_p
lib.create_ringroad.argtypes = [ctypes.c_int]
lib.create_ringroad.restype = ctypes.c_void_p
lib.create_forward.argtypes = [ctypes.c_double]
lib.create_forward.restype = ctypes.c_void_p
lib.get_instruction_description.argtypes = [ctypes.c_void_p]
lib.get_instruction_description.restype = ctypes.c_char_p
lib.delete_instruction.argtypes = [ctypes.c_void_p]

instructions = [
    lib.create_start(),
    lib.create_turn(b"left"),
    lib.create_forward(150.5),
    lib.create_ringroad(2),
    lib.create_turn(b"right"),
    lib.create_finish()
]

for inst in instructions:
    desc = lib.get_instruction_description(inst)
    print(desc.decode('utf-8'))
    lib.delete_instruction(inst)
