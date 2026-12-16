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
    : bookRepository_(bookRepository), authorRepository_(authorRepository) {}

void BookQueryService::registerMetric(std::string key, std::unique_ptr<IBookMetric> metric) {
    if (key.empty() || !metric) {
        throw std::invalid_argument("Invalid book metric registration");
    }

    const bool inserted = metrics_.emplace(std::move(key), std::move(metric)).second;

    if (!inserted) {
        throw std::invalid_argument("Metric is already registered");
    }
}

models::BookInfo BookQueryService::enrichWithAuthor(models::BookInfo book) const {
    const auto author = authorRepository_.findById(book.authorId);
    book.authorName = author.has_value() ? author->getFullName() : "<unknown>";
    return book;
}

std::optional<models::BookInfo> BookQueryService::getBookById(int id) const {
    const auto book = bookRepository_.findById(id);

    if (!book.has_value()) {
        return std::nullopt;
    }

    return enrichWithAuthor(*book);
}

std::vector<models::BookInfo> BookQueryService::getAllBooks() const {
    auto books = bookRepository_.findAll();

    for (auto& book : books) {
        book = enrichWithAuthor(std::move(book));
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
    const auto books = bookRepository_.findAll();

    return static_cast<std::size_t>(std::count_if(
        books.begin(), books.end(), [&criterion](const models::BookInfo& book) { return criterion.matches(book); }));
}

double BookQueryService::calculateTotalPrice() const {
    const auto books = bookRepository_.findAll();

    return std::accumulate(
        books.begin(), books.end(), 0.0, [](double total, const models::BookInfo& book) { return total + book.price; });
}

double BookQueryService::calculateAveragePrice() const {
    const auto books = bookRepository_.findAll();

    if (books.empty()) {
        return 0.0;
    }

    const double total = std::accumulate(
        books.begin(), books.end(), 0.0, [](double sum, const models::BookInfo& book) { return sum + book.price; });
    return total / static_cast<double>(books.size());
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
    const auto it = metrics_.find(metricKey);

    if (it == metrics_.end()) {
        throw std::invalid_argument("Unknown metric: " + metricKey);
    }

    const IBookMetric& metric = *it->second;
    auto books = getAllBooks();

    std::vector<models::BookInfo> valued;
    std::vector<double> values;
    valued.reserve(books.size());
    values.reserve(books.size());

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
