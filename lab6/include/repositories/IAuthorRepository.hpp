#pragma once

#include "repositories/IAuthorReader.hpp"
#include "repositories/IAuthorWriter.hpp"

namespace bookstore::repositories {

class IAuthorRepository : public IAuthorReader, public IAuthorWriter {
public:
    ~IAuthorRepository() override = default;
};

}
