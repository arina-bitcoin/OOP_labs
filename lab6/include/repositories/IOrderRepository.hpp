#pragma once

#include "repositories/IOrderReader.hpp"
#include "repositories/IOrderWriter.hpp"

namespace bookstore::repositories {

class IOrderRepository : public IOrderReader, public IOrderWriter {
public:
    ~IOrderRepository() override = default;
};

}
