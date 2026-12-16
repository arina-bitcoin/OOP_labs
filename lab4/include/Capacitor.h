#pragma once

#include "Component.h"

class Capacitor : public Component {
public:
    Capacitor() : c_(0.0), polar_(false) {}
    Capacitor(double c, bool polar) : c_(c), polar_(polar) {}

    double capacitance() const { return c_; }
    bool isElectrolytic() const { return polar_; } 

    double metric() const override { return 1.0 / (omega() * c_); }
    const char* name() const override { return "Capacitor"; }
    std::ostream& print(std::ostream& os) const override;
    std::istream& read(std::istream& is) override;

private:
    double c_;   
    bool polar_;  
};
