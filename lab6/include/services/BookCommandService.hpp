#pragma once

#include "factories/BookRegistry.hpp"
#include "factories/CriteriaRegistry.hpp"
#include "repositories/IBookRepository.hpp"

#include <cstddef>
#include <string>

namespace bookstore::services {

class BookCommandService {
private:
    repositories::IBookRepository& bookRepository_;
    factories::BookRegistry& bookRegistry_;
    factories::CriteriaRegistry& criteriaRegistry_;

public:
    BookCommandService(repositories::IBookRepository& bookRepository,
        factories::BookRegistry& bookRegistry,
        factories::CriteriaRegistry& criteriaRegistry);

    void addBook(const std::string& type, const factories::BookData& data);
    bool updateBook(const std::string& type, const factories::BookData& data);
    bool removeBook(int id);
    std::size_t removeBooksByCriteria(const std::string& criterionType, const std::string& value);
};

}
