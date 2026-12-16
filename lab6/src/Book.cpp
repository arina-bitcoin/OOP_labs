#include "models/Book.hpp"

#include <cmath>
#include <stdexcept>
#include <utility>

namespace bookstore::models {

Book::Book(int id, std::string isbn, std::string title, int authorId, double price)
    : id_(id), title_(std::move(title)), isbn_(std::move(isbn)), authorId_(authorId), price_(price) {
    if (id_ < 0) {
        throw std::invalid_argument("Book ID cannot be negative");
    }

    if (isbn_.empty()) {
        throw std::invalid_argument("ISBN cannot be empty");
    }

    if (title_.empty()) {
        throw std::invalid_argument("Title cannot be empty");
    }

    if (authorId_ < 0) {
        throw std::invalid_argument("Author ID cannot be negative");
    }

    if (!std::isfinite(price_) || price_ < 0.0) {
        throw std::invalid_argument("Price must be a non-negative finite number");
    }
}

int Book::getId() const noexcept {
    return id_;
}

const std::string& Book::getTitle() const noexcept {
    return title_;
}

const std::string& Book::getIsbn() const noexcept {
    return isbn_;
}

int Book::getAuthorId() const noexcept {
    return authorId_;
}

double Book::getPrice() const noexcept {
    return price_;
}

common::Attributes Book::attributes() const {
    common::Attributes result;
    result.set(kIdKey, id_);
    result.set(kIsbnKey, isbn_);
    result.set(kTitleKey, title_);
    result.set(kAuthorIdKey, authorId_);
    result.set(kPriceKey, price_);
    result.set(kBookTypeKey, getBookType());
    return result;
}

}
