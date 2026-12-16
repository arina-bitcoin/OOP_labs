#include "criteria/IsbnCriteria.hpp"

#include <stdexcept>
#include <utility>

namespace bookstore::criteria {

IsbnCriteria::IsbnCriteria(std::string isbn) : isbn_(std::move(isbn)) {
    if (isbn_.empty()) {
        throw std::invalid_argument("ISBN cannot be empty");
    }
}

bool IsbnCriteria::matches(const models::Book& book) const {
    return book.getIsbn() == isbn_;
}

}
