
#include "Major.h"

Major::Major() {
    code = 0;
    name = "";
    capacity = 0;
}

Major::Major(int c, const std::string& n, int cap) {
    code = c;
    name = n;
    capacity = cap;
}

int Major::getCode() const {
    return code;
}

std::string Major::getName() const {
    return name;
}

int Major::getCapacity() const {
    return capacity;
}

void Major::setCode(int c) {
    code = c;
}

void Major::setName(const std::string& n) {
    name = n;
}

void Major::setCapacity(int cap) {
    capacity = cap;
}
