#pragma once

#include "common/Attributes.hpp"
#include "criteria/IBookCriteria.hpp"
#include "factories/IBookFactory.hpp"
#include "repositories/IAuthorReader.hpp"
#include "repositories/IBookRepository.hpp"
#include "repositories/IOrderReader.hpp"
#include "services/BookInfoEnricher.hpp"
#include "services/IBookCommandService.hpp"

#include <cstddef>
#include <string>

namespace bookstore::services {

class BookCommandService : public IBookCommandService {
private:
    repositories::IBookRepository& bookRepository_;
    const factories::IBookFactory& bookFactory_;
    const repositories::IAuthorReader& authorRepository_;
    BookInfoEnricher enricher_;
    const repositories::IOrderReader& orderRepository_;

    void ensureAuthorExists(int authorId) const;

public:
    BookCommandService(repositories::IBookRepository& bookRepository,
        const factories::IBookFactory& bookFactory,
        const repositories::IAuthorReader& authorRepository,
        const repositories::IOrderReader& orderRepository);

    void addBook(const std::string& type, const common::Attributes& attributes) override;
    bool updateBook(const std::string& type, const common::Attributes& attributes) override;
    bool removeBook(int id) override;
    std::size_t removeBooksByCriteria(const criteria::IBookCriteria& criterion) override;
};

}
