#include "forward.hpp"

Forward::Forward(double dist) : distance(dist) {}

std::string Forward::getDescription() const {
    return "Drive straight for " + std::to_string(distance) + " meters";
}
