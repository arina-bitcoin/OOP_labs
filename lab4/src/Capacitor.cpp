#include "Capacitor.h"

std::ostream& Capacitor::print(std::ostream& os) const {
    os << "Capacitor: " << c_ << " F polar=" << (polar_ ? 1 : 0);
    return os;
}

std::istream& Capacitor::read(std::istream& is) {
    int polar = 0;
    is >> c_ >> polar;
    polar_ = (polar != 0);
    return is;
}
