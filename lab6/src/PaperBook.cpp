#include "models/PaperBook.hpp"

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

PaperBook PaperBook::fromAttributes(const common::Attributes& attributes) {
    return PaperBook(attributes.getInt("id"),
        attributes.getString("isbn"),
        attributes.getString("title"),
        attributes.getInt("authorId"),
        attributes.getDouble("price"),
        attributes.getInt("pageCount"),
        attributes.getString("coverType"));
}

int PaperBook::getPageCount() const noexcept {
    return pageCount_;
}

const std::string& PaperBook::getCoverType() const noexcept {
    return coverType_;
}

common::Attributes PaperBook::attributes() const {
    common::Attributes result = Book::attributes();
    result.set("pageCount", pageCount_);
    result.set("coverType", coverType_);
    return result;
}

std::string PaperBook::getBookType() const {
    return std::string(kTypeName);
}

}
