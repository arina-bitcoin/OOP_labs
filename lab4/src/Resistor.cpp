#include "Resistor.h"

std::ostream& Resistor::print(std::ostream& os) const {
    os << "Resistor: " << r_ << " tol=" << tol_ << "%";
    return os;
}

std::istream& Resistor::read(std::istream& is) {
    is >> r_ >> tol_;
    return is;
}
