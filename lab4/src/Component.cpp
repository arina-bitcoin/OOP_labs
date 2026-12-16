#include "Component.h"

void Component::setFrequency(double f) {
    frequency_ = f;
}

bool Component::operator==(const Component& other) const {
    return almostEqual(metric(), other.metric());
}

std::ostream& operator<<(std::ostream& os, const Component& c) {
    return c.print(os);
}

std::istream& operator>>(std::istream& is, Component& c) {
    return c.read(is);
}
