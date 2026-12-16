#pragma once

#include "Component.h"

class Inductor : public Component {
public:
    Inductor() : l_(0.0), airCore_(false) {}
    Inductor(double l, bool airCore) : l_(l), airCore_(airCore) {}

    double inductance() const { return l_; }
    bool isAirCore() const { return airCore_; }  

    double metric() const override { return omega() * l_; }
    const char* name() const override { return "Inductor"; }
    std::ostream& print(std::ostream& os) const override;
    std::istream& read(std::istream& is) override;

private:
    double l_;     
    bool airCore_;   
};
