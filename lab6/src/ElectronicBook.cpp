#include "models/ElectronicBook.hpp"

#include <iostream>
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

    if (fileSizeMb_ <= 0.0) {
        throw std::invalid_argument("File size must be positive");
    }
}

const std::string& ElectronicBook::getFileFormat() const noexcept {
    return fileFormat_;
}

double ElectronicBook::getFileSizeMb() const noexcept {
    return fileSizeMb_;
}

std::string ElectronicBook::getBookType() const {
    return "Electronic";
}

void ElectronicBook::displayInfo() const {
    Book::displayInfo();

    std::cout << "File format: " << fileFormat_ << '\n' << "File size: " << fileSizeMb_ << " MB\n";
}

}
