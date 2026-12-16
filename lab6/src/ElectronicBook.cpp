#include "models/ElectronicBook.hpp"

#include <cmath>
#include <stdexcept>
#include <utility>

namespace bookstore::models {

ElectronicBook::ElectronicBook(
    int id, std::string isbn, std::string title, int authorId, double price, std::string fileFormat, double fileSizeMb)
    : Book(id, std::move(isbn), std::move(title), authorId, price),
      fileFormat_(std::move(fileFormat)),
      fileSizeMb_(fileSizeMb) {
    if (fileFormat_.empty()) {
        throw std::invalid_argument("File format cannot be empty");
    }

    if (!std::isfinite(fileSizeMb_) || fileSizeMb_ <= 0.0) {
        throw std::invalid_argument("File size must be positive");
    }
}

ElectronicBook ElectronicBook::fromAttributes(const common::Attributes& attributes) {
    return ElectronicBook(attributes.getInt(kIdKey),
        attributes.getString(kIsbnKey),
        attributes.getString(kTitleKey),
        attributes.getInt(kAuthorIdKey),
        attributes.getDouble(kPriceKey),
        attributes.getString(kFileFormatKey),
        attributes.getDouble(kFileSizeMbKey));
}

common::Attributes ElectronicBook::attributes() const {
    common::Attributes result = Book::attributes();
    result.set(kFileFormatKey, fileFormat_);
    result.set(kFileSizeMbKey, fileSizeMb_);
    return result;
}

std::string ElectronicBook::getBookType() const {
    return std::string(kTypeName);
}

}
