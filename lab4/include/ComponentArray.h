#pragma once

#include <cstddef>

#include "Component.h"

class ComponentArray {
public:
    ComponentArray() = default;
    ~ComponentArray();

    ComponentArray(const ComponentArray& other);
    ComponentArray(ComponentArray&& other) noexcept;
    ComponentArray& operator=(const ComponentArray& other);
    ComponentArray& operator=(ComponentArray&& other) noexcept;

    void add(Component* component);

    std::size_t size() const { return size_; }
    const Component& operator[](std::size_t i) const { return *data_[i]; }
    Component& operator[](std::size_t i) { return *data_[i]; }

    double totalMetric() const;

    struct TypeCounts {
        std::size_t resistors = 0;
        std::size_t capacitors = 0;
        std::size_t inductors = 0;
    };
    TypeCounts countByType() const;

private:
    void swapWith(ComponentArray& other) noexcept;

    Component** data_ = nullptr;
    std::size_t size_ = 0;
    std::size_t capacity_ = 0;
};
