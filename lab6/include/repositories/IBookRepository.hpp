#pragma once

#include "repositories/IBookReader.hpp"
#include "repositories/IBookWriter.hpp"

namespace bookstore::repositories {

class IBookRepository : public IBookReader, public IBookWriter {
public:
    ~IBookRepository() override = default;
};

}
