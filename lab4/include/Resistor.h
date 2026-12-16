#pragma once

#include "Component.h"

class Resistor : public Component {
public:
    Resistor() : r_(0.0), tol_(0.0) {}
    Resistor(double r, double tol) : r_(r), tol_(tol) {}

    double resistance() const { return r_; }
    double tolerance() const { return tol_; }  

    double metric() const override { return r_; }
    const char* name() const override { return "Resistor"; }
    std::ostream& print(std::ostream& os) const override;
    std::istream& read(std::istream& is) override;

private:
    double r_;  
    double tol_; 
};
