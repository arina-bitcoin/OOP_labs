#include "ComponentArray.h"

#include <algorithm>
#include <utility>

#include "Capacitor.h"
#include "Inductor.h"
#include "Resistor.h"

ComponentArray::~ComponentArray() {
    for (std::size_t i = 0; i < size_; ++i) {
        delete data_[i];
    }
    delete[] data_;
}

ComponentArray::ComponentArray(const ComponentArray& other)
    : size_(other.size_), capacity_(other.capacity_) {
    data_ = capacity_ ? new Component*[capacity_] : nullptr;
    for (std::size_t i = 0; i < size_; ++i) {
        if (auto* r = dynamic_cast<Resistor*>(other.data_[i])) {
            data_[i] = new Resistor(*r);
        } else if (auto* c = dynamic_cast<Capacitor*>(other.data_[i])) {
            data_[i] = new Capacitor(*c);
        } else if (auto* l = dynamic_cast<Inductor*>(other.data_[i])) {
            data_[i] = new Inductor(*l);
        } else {
            data_[i] = nullptr;
        }
    }
}

ComponentArray::ComponentArray(ComponentArray&& other) noexcept {
    swapWith(other);
}

ComponentArray& ComponentArray::operator=(const ComponentArray& other) {
    if (this != &other) {
        ComponentArray tmp(other);
        swapWith(tmp);
    }
    return *this;
}

ComponentArray& ComponentArray::operator=(ComponentArray&& other) noexcept {
    if (this != &other) {
        swapWith(other);
    }
    return *this;
}

void ComponentArray::add(Component* component) {
    if (size_ == capacity_) {
        capacity_ = capacity_ ? capacity_ * 2 : 4;
        Component** newData = new Component*[capacity_];
        std::copy(data_, data_ + size_, newData);
        delete[] data_;
        data_ = newData;
    }
    data_[size_++] = component;
}

double ComponentArray::totalMetric() const {
    double sum = 0.0;
    for (std::size_t i = 0; i < size_; ++i) {
        sum += data_[i]->metric();
    }
    return sum;
}

ComponentArray::TypeCounts ComponentArray::countByType() const {
    TypeCounts counts;
    for (std::size_t i = 0; i < size_; ++i) {
        if (dynamic_cast<Resistor*>(data_[i])) {
            ++counts.resistors;
        } else if (dynamic_cast<Capacitor*>(data_[i])) {
            ++counts.capacitors;
        } else if (dynamic_cast<Inductor*>(data_[i])) {
            ++counts.inductors;
        }
    }
    return counts;
}

void ComponentArray::swapWith(ComponentArray& other) noexcept {
    std::swap(data_, other.data_);
    std::swap(size_, other.size_);
    std::swap(capacity_, other.capacity_);
}
