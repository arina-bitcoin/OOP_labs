#include "services/BookQueryService.hpp"

#include <algorithm>
#include <cstddef>
#include <iterator>
#include <numeric>
#include <stdexcept>
#include <utility>
#include <vector>

namespace bookstore::services {

BookQueryService::BookQueryService(
    const repositories::IBookReader& bookRepository, const repositories::IAuthorReader& authorRepository)
    : bookRepository_(bookRepository), enricher_(authorRepository) {}

void BookQueryService::registerMetric(std::string key, std::unique_ptr<IBookMetric> metric) {
    if (key.empty() || !metric) {
        throw std::invalid_argument("Invalid book metric registration");
    }

    const bool inserted = metrics_.emplace(std::move(key), std::move(metric)).second;

    if (!inserted) {
        throw std::invalid_argument("Metric is already registered");
    }
}

const IBookMetric& BookQueryService::metricFor(const std::string& metricKey) const {
    const auto it = metrics_.find(metricKey);

    if (it == metrics_.end()) {
        throw std::invalid_argument("Unknown metric: " + metricKey);
    }

    return *it->second;
}

std::optional<models::BookInfo> BookQueryService::getBookById(int id) const {
    const auto book = bookRepository_.findById(id);

    if (!book.has_value()) {
        return std::nullopt;
    }

    return enricher_.enrich(*book);
}

std::vector<models::BookInfo> BookQueryService::getAllBooks() const {
    auto books = bookRepository_.findAll();

    for (auto& book : books) {
        book = enricher_.enrich(std::move(book));
    }

    return books;
}

std::vector<models::BookInfo> BookQueryService::findBooks(const criteria::IBookCriteria& criterion) const {
    const auto books = getAllBooks();

    std::vector<models::BookInfo> result;
    std::copy_if(books.begin(), books.end(), std::back_inserter(result), [&criterion](const models::BookInfo& book) {
        return criterion.matches(book);
    });

    return result;
}

std::size_t BookQueryService::countBooks(const criteria::IBookCriteria& criterion) const {
    const auto books = getAllBooks();

    return static_cast<std::size_t>(std::count_if(
        books.begin(), books.end(), [&criterion](const models::BookInfo& book) { return criterion.matches(book); }));
}

double BookQueryService::calculateTotal(const std::string& metricKey) const {
    const IBookMetric& metric = metricFor(metricKey);
    const auto books = bookRepository_.findAll();

    return std::accumulate(books.begin(), books.end(), 0.0, [&metric](double total, const models::BookInfo& book) {
        const auto value = metric.valueOf(book);
        return value.has_value() ? total + *value : total;
    });
}

double BookQueryService::calculateAverage(const std::string& metricKey) const {
    const IBookMetric& metric = metricFor(metricKey);
    const auto books = bookRepository_.findAll();

    const auto [total, valuedCount] = std::accumulate(books.begin(),
        books.end(),
        std::pair<double, std::size_t>{0.0, 0U},
        [&metric](std::pair<double, std::size_t> acc, const models::BookInfo& book) {
            const auto value = metric.valueOf(book);
            if (value.has_value()) {
                acc.first += *value;
                ++acc.second;
            }
            return acc;
        });

    if (valuedCount == 0) {
        return 0.0;
    }

    return total / static_cast<double>(valuedCount);
}

std::vector<std::string> BookQueryService::metricKeys() const {
    std::vector<std::string> result;
    result.reserve(metrics_.size());

    for (const auto& entry : metrics_) {
        result.push_back(entry.first);
    }

    return result;
}

std::vector<models::BookInfo> BookQueryService::getTopN(const std::string& metricKey, std::size_t count) const {
    const IBookMetric& metric = metricFor(metricKey);
    auto books = getAllBooks();

    std::vector<models::BookInfo> valued;
    std::vector<double> values;

    for (auto& book : books) {
        const auto value = metric.valueOf(book);

        if (value.has_value()) {
            values.push_back(*value);
            valued.push_back(std::move(book));
        }
    }

    const std::size_t resultCount = std::min(count, valued.size());
    std::vector<std::size_t> indices(valued.size());
    std::iota(indices.begin(), indices.end(), 0U);

    std::partial_sort(indices.begin(),
        indices.begin() + static_cast<std::ptrdiff_t>(resultCount),
        indices.end(),
        [&values](std::size_t first, std::size_t second) { return values[first] > values[second]; });

    std::vector<models::BookInfo> result;
    result.reserve(resultCount);

    for (std::size_t i = 0; i < resultCount; ++i) {
        result.push_back(std::move(valued[indices[i]]));
    }

    return result;
}

}
