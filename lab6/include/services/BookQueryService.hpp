#pragma once

#include "factories/CriteriaRegistry.hpp"
#include "models/Book.hpp"
#include "repositories/IBookRepository.hpp"

#include <cstddef>
#include <string>
#include <vector>

namespace bookstore::services {

class BookQueryService {
private:
    const repositories::IBookRepository& bookRepository_;
    const factories::CriteriaRegistry& criteriaRegistry_;

public:
    BookQueryService(
        const repositories::IBookRepository& bookRepository, const factories::CriteriaRegistry& criteriaRegistry);

    std::vector<const models::Book*> findBooks(const std::string& criterionType, const std::string& value) const;
    std::size_t countBooks(const std::string& criterionType, const std::string& value) const;
    std::vector<const models::Book*> getAllBooks() const;

    double calculateTotalPrice() const;
    double calculateAveragePrice() const;
    std::vector<const models::Book*> getTopNByPrice(std::size_t count) const;
};

}
