#pragma once

#include "criteria/IBookCriteria.hpp"
#include "models/BookInfo.hpp"

#include <cstddef>
#include <optional>
#include <string>
#include <vector>

namespace bookstore::services {

class IBookQueryService {
public:
    virtual ~IBookQueryService() = default;

    virtual std::optional<models::BookInfo> getBookById(int id) const = 0;
    virtual std::vector<models::BookInfo> getAllBooks() const = 0;
    virtual std::vector<models::BookInfo> findBooks(const criteria::IBookCriteria& criterion) const = 0;
    virtual std::size_t countBooks(const criteria::IBookCriteria& criterion) const = 0;
    virtual double calculateTotal(const std::string& metricKey) const = 0;
    virtual double calculateAverage(const std::string& metricKey) const = 0;
    virtual std::vector<std::string> metricKeys() const = 0;
    virtual std::vector<models::BookInfo> getTopN(const std::string& metricKey, std::size_t count) const = 0;
};

}
