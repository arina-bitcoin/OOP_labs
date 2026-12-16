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
    return ElectronicBook(attributes.getInt("id"),
        attributes.getString("isbn"),
        attributes.getString("title"),
        attributes.getInt("authorId"),
        attributes.getDouble("price"),
        attributes.getString("fileFormat"),
        attributes.getDouble("fileSizeMb"));
}

const std::string& ElectronicBook::getFileFormat() const noexcept {
    return fileFormat_;
}

double ElectronicBook::getFileSizeMb() const noexcept {
    return fileSizeMb_;
}

common::Attributes ElectronicBook::attributes() const {
    common::Attributes result = Book::attributes();
    result.set("fileFormat", fileFormat_);
    result.set("fileSizeMb", fileSizeMb_);
    return result;
}

std::string ElectronicBook::getBookType() const {
    return std::string(kTypeName);
}

}
