#pragma once

#include "criteria/IBookCriteria.hpp"
#include "models/BookInfo.hpp"
#include "repositories/IAuthorReader.hpp"
#include "repositories/IBookReader.hpp"
#include "services/BookInfoEnricher.hpp"
#include "services/IBookMetric.hpp"
#include "services/IBookQueryService.hpp"

#include <cstddef>
#include <map>
#include <memory>
#include <optional>
#include <string>
#include <vector>

namespace bookstore::services {

class BookQueryService : public IBookQueryService {
private:
    const repositories::IBookReader& bookRepository_;
    BookInfoEnricher enricher_;
    std::map<std::string, std::unique_ptr<IBookMetric>> metrics_;

    const IBookMetric& metricFor(const std::string& metricKey) const;

public:
    BookQueryService(
        const repositories::IBookReader& bookRepository, const repositories::IAuthorReader& authorRepository);

    void registerMetric(std::string key, std::unique_ptr<IBookMetric> metric);

    std::optional<models::BookInfo> getBookById(int id) const override;
    std::vector<models::BookInfo> getAllBooks() const override;
    std::vector<models::BookInfo> findBooks(const criteria::IBookCriteria& criterion) const override;
    std::size_t countBooks(const criteria::IBookCriteria& criterion) const override;
    double calculateTotal(const std::string& metricKey) const override;
    double calculateAverage(const std::string& metricKey) const override;
    std::vector<std::string> metricKeys() const override;
    std::vector<models::BookInfo> getTopN(const std::string& metricKey, std::size_t count) const override;
};

}
