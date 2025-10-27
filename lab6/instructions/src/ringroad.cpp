#include "ringroad.hpp"

Ringroad::Ringroad(int exit) : exitNumber(exit) {}

std::string Ringroad::getDescription() const {
    return "Take exit " + std::to_string(exitNumber) + " from the ring road";
}
