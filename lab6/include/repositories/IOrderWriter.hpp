#pragma once

#include "models/Order.hpp"

namespace bookstore::repositories {

class IOrderWriter {
public:
    virtual ~IOrderWriter() = default;

    virtual void add(const models::Order& order) = 0;
    virtual bool update(const models::Order& order) = 0;
    virtual bool remove(int id) = 0;
};

}
