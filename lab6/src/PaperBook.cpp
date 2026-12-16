#include "models/PaperBook.hpp"

#include <iostream>
#include <stdexcept>
#include <utility>

namespace bookstore::models {

PaperBook::PaperBook(
    int id, std::string isbn, std::string title, int authorId, double price, int pageCount, std::string coverType)
    : Book(id, std::move(isbn), std::move(title), authorId, price),
      pageCount_(pageCount),
      coverType_(std::move(coverType)) {
    if (pageCount_ <= 0) {
        throw std::invalid_argument("Page count must be positive");
    }

    if (coverType_.empty()) {
        throw std::invalid_argument("Cover type cannot be empty");
    }
}

int PaperBook::getPageCount() const noexcept {
    return pageCount_;
}

const std::string& PaperBook::getCoverType() const noexcept {
    return coverType_;
}

std::string PaperBook::getBookType() const {
    return "Paper";
}

void PaperBook::displayInfo() const {
    Book::displayInfo();

    std::cout << "Page count: " << pageCount_ << '\n' << "Cover type: " << coverType_ << '\n';
}

}
