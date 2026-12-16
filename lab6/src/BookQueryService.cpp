#include "services/BookQueryService.hpp"

#include <algorithm>
#include <cstddef>
#include <iterator>
#include <numeric>
#include <vector>

namespace bookstore::services {
namespace {

double sumPrices(const std::vector<const models::Book*>& books) {
    return std::accumulate(books.begin(), books.end(), 0.0, [](double total, const models::Book* book) {
        return total + book->getPrice();
    });
}

}

BookQueryService::BookQueryService(
    const repositories::IBookRepository& bookRepository, const factories::CriteriaRegistry& criteriaRegistry)
    : bookRepository_(bookRepository), criteriaRegistry_(criteriaRegistry) {}

std::vector<const models::Book*> BookQueryService::findBooks(
    const std::string& criterionType, const std::string& value) const {
    auto criterion = criteriaRegistry_.create(criterionType, value);
    const auto books = bookRepository_.findAll();

    std::vector<const models::Book*> result;
    std::copy_if(books.begin(), books.end(), std::back_inserter(result), [&criterion](const models::Book* book) {
        return criterion->matches(*book);
    });

    return result;
}

std::size_t BookQueryService::countBooks(const std::string& criterionType, const std::string& value) const {
    auto criterion = criteriaRegistry_.create(criterionType, value);
    const auto books = bookRepository_.findAll();

    return static_cast<std::size_t>(std::count_if(
        books.begin(), books.end(), [&criterion](const models::Book* book) { return criterion->matches(*book); }));
}

std::vector<const models::Book*> BookQueryService::getAllBooks() const {
    return bookRepository_.findAll();
}

double BookQueryService::calculateTotalPrice() const {
    return sumPrices(bookRepository_.findAll());
}

double BookQueryService::calculateAveragePrice() const {
    const auto books = bookRepository_.findAll();

    if (books.empty()) {
        return 0.0;
    }

    return sumPrices(books) / static_cast<double>(books.size());
}

std::vector<const models::Book*> BookQueryService::getTopNByPrice(std::size_t count) const {
    auto books = bookRepository_.findAll();
    const std::size_t resultCount = std::min(count, books.size());

    std::partial_sort(books.begin(),
        books.begin() + static_cast<std::ptrdiff_t>(resultCount),
        books.end(),
        [](const models::Book* first, const models::Book* second) { return first->getPrice() > second->getPrice(); });
    books.resize(resultCount);

    return books;
}

}
