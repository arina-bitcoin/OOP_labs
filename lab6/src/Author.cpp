#include "models/Author.hpp"

#include <stdexcept>
#include <utility>

namespace bookstore::models {

Author::Author(int id, std::string firstName, std::string lastName, std::string country)
    : id_(id), firstName_(std::move(firstName)), lastName_(std::move(lastName)), country_(std::move(country)) {
    if (id_ < 0) {
        throw std::invalid_argument("Author ID cannot be negative");
    }

    if (firstName_.empty()) {
        throw std::invalid_argument("First name cannot be empty");
    }

    if (lastName_.empty()) {
        throw std::invalid_argument("Last name cannot be empty");
    }
}

int Author::getId() const noexcept {
    return id_;
}

const std::string& Author::getFirstName() const noexcept {
    return firstName_;
}

const std::string& Author::getLastName() const noexcept {
    return lastName_;
}

std::string Author::getFullName() const {
    return firstName_ + " " + lastName_;
}

const std::string& Author::getCountry() const noexcept {
    return country_;
}

void Author::setFirstName(std::string firstName) {
    if (firstName.empty()) {
        throw std::invalid_argument("First name cannot be empty");
    }

    firstName_ = std::move(firstName);
}

void Author::setLastName(std::string lastName) {
    if (lastName.empty()) {
        throw std::invalid_argument("Last name cannot be empty");
    }

    lastName_ = std::move(lastName);
}

void Author::setCountry(std::string country) {
    country_ = std::move(country);
}

bool Author::operator<(const Author& other) const noexcept {
    return id_ < other.id_;
}

bool Author::operator==(const Author& other) const noexcept {
    return id_ == other.id_;
}

}
