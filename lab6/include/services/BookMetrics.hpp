#pragma once

#include "services/IBookMetric.hpp"

namespace bookstore::services {

class PriceMetric : public IBookMetric {
public:
    std::optional<double> valueOf(const models::BookInfo& book) const override;
};

class PageCountMetric : public IBookMetric {
public:
    std::optional<double> valueOf(const models::BookInfo& book) const override;
};

class FileSizeMetric : public IBookMetric {
public:
    std::optional<double> valueOf(const models::BookInfo& book) const override;
};

}
