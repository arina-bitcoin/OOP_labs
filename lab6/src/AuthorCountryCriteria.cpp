#include "criteria/AuthorCountryCriteria.hpp"

#include <stdexcept>
#include <utility>

namespace bookstore::criteria {

AuthorCountryCriteria::AuthorCountryCriteria(std::string country, const repositories::IAuthorReader& authorRepository)
    : country_(std::move(country)) {
    if (country_.empty()) {
        throw std::invalid_argument("Country cannot be empty");
    }

    for (const auto& author : authorRepository.findAll()) {
        if (author.getCountry() == country_) {
            authorIds_.insert(author.getId());
        }
    }
}

bool AuthorCountryCriteria::matches(const models::BookInfo& book) const {
    return authorIds_.contains(book.authorId);
}

}
