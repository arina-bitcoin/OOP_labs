#include "services/BookInfoEnricher.hpp"

#include <utility>

namespace bookstore::services {

BookInfoEnricher::BookInfoEnricher(const repositories::IAuthorReader& authorRepository)
    : authorRepository_(authorRepository) {}

models::BookInfo BookInfoEnricher::enrich(models::BookInfo book) const {
    const auto author = authorRepository_.findById(book.authorId);
    book.authorName = author.has_value() ? author->getFullName() : "<unknown>";
    return book;
}

}
