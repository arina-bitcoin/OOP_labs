#include "Inductor.h"

std::ostream& Inductor::print(std::ostream& os) const {
    os << "Inductor: " << l_ << " air_core=" << (airCore_ ? 1 : 0);
    return os;
}

std::istream& Inductor::read(std::istream& is) {
    int airCore = 0;
    is >> l_ >> airCore;
    airCore_ = (airCore != 0); 
    return is;
}
