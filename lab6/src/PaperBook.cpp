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
    return PaperBook(attributes.getInt(kIdKey),
        attributes.getString(kIsbnKey),
        attributes.getString(kTitleKey),
        attributes.getInt(kAuthorIdKey),
        attributes.getDouble(kPriceKey),
        attributes.getInt(kPageCountKey),
        attributes.getString(kCoverTypeKey));
}

common::Attributes PaperBook::attributes() const {
    common::Attributes result = Book::attributes();
    result.set(kPageCountKey, pageCount_);
    result.set(kCoverTypeKey, coverType_);
    return result;
}

std::string PaperBook::getBookType() const {
    return std::string(kTypeName);
}

}
