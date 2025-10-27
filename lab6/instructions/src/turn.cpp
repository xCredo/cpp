#include "turn.hpp"

Turn::Turn(const std::string& dir) : direction(dir) {}

std::string Turn::getDescription() const {
    return "Turn " + direction;
}
