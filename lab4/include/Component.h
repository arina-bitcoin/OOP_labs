#pragma once

#include <cmath>
#include <iostream>
#include <numbers>

class Component {
public:
    static constexpr double EPS = 1e-6;

    virtual ~Component() = default;

    virtual double metric() const = 0;             
    virtual const char* name() const = 0;           
    virtual std::ostream& print(std::ostream& os) const = 0;
    virtual std::istream& read(std::istream& is) = 0;
    
    static double frequency() { return frequency_; }
    static void setFrequency(double f);
    static double omega() { return 2.0 * std::numbers::pi * frequency_; }

    explicit operator double() const { return metric(); }

    bool operator==(const Component& other) const;
    bool operator!=(const Component& other) const { return !(*this == other); }

protected:
    static bool almostEqual(double a, double b) {
        return std::fabs(a - b) < EPS;
    }

private:
    inline static double frequency_ = 50.0; 
};


std::ostream& operator<<(std::ostream& os, const Component& c);
std::istream& operator>>(std::istream& is, Component& c);
