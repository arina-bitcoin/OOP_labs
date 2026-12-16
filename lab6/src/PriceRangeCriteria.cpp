#include "criteria/PriceRangeCriteria.hpp"

#include <cmath>
#include <stdexcept>

namespace bookstore::criteria {

PriceRangeCriteria::PriceRangeCriteria(double minPrice, double maxPrice) : minPrice_(minPrice), maxPrice_(maxPrice) {
    if (!std::isfinite(minPrice_) || !std::isfinite(maxPrice_) || minPrice_ < 0.0 || maxPrice_ < minPrice_) {
        throw std::invalid_argument("Invalid price range");
    }
}

bool PriceRangeCriteria::matches(const models::BookInfo& book) const {
    return book.price >= minPrice_ && book.price <= maxPrice_;
}

}
