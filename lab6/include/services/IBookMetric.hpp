#pragma once

#include "models/BookInfo.hpp"

#include <optional>

namespace bookstore::services {

class IBookMetric {
public:
    virtual ~IBookMetric() = default;

    virtual std::optional<double> valueOf(const models::BookInfo& book) const = 0;
};

}
