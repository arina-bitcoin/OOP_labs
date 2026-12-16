#include "criteria/TitleCriteria.hpp"

#include <stdexcept>
#include <utility>

namespace bookstore::criteria {

TitleCriteria::TitleCriteria(std::string title) : title_(std::move(title)) {
    if (title_.empty()) {
        throw std::invalid_argument("Title cannot be empty");
    }
}

bool TitleCriteria::matches(const models::BookInfo& book) const {
    return book.title.find(title_) != std::string::npos;
}

}
