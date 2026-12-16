#include "models/Book.hpp"

#include <iostream>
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

    if (price_ < 0.0) {
        throw std::invalid_argument("Price cannot be negative");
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

void Book::setTitle(std::string title) {
    if (title.empty()) {
        throw std::invalid_argument("Title cannot be empty");
    }

    title_ = std::move(title);
}

void Book::setPrice(double price) {
    if (price < 0.0) {
        throw std::invalid_argument("Price cannot be negative");
    }

    price_ = price;
}

void Book::displayInfo() const {
    std::cout << "ID: " << id_ << '\n'
              << "ISBN: " << isbn_ << '\n'
              << "Title: " << title_ << '\n'
              << "Author ID: " << authorId_ << '\n'
              << "Price: " << price_ << '\n'
              << "Type: " << getBookType() << '\n';
}

}
