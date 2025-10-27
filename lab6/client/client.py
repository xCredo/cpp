import ctypes
import sys
import os

    lib_name = "libinstructions_c.so"
lib_path = os.path.join(os.path.dirname(__file__), "..", "build", lib_name)

try:
    lib = ctypes.CDLL(lib_path)
except Exception as e:
    print(f"Failed to load library: {e}")
    sys.exit(1)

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

def create_route():
    """Создает и возвращает маршрут из инструкций"""
    return [
        lib.create_start(),
        lib.create_turn(b"left"),
        lib.create_forward(150.5),
        lib.create_ringroad(2),
        lib.create_turn(b"right"),
        lib.create_forward(200.0),
        lib.create_finish()
    ]

def print_route(instructions):
    """Печатает маршрут"""
    print("Navigation route:")
    print("----------------")
    for i, inst in enumerate(instructions, 1):
        desc = lib.get_instruction_description(inst)
        print(f"{i}. {desc.decode('utf-8')}")
        lib.delete_instruction(inst)

if __name__ == "__main__":
    route = create_route()
    print_route(route)
