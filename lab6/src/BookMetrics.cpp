#include "services/BookMetrics.hpp"

#include "models/ElectronicBook.hpp"
#include "models/PaperBook.hpp"

namespace bookstore::services {

std::optional<double> PriceMetric::valueOf(const models::BookInfo& book) const {
    return book.price;
}

std::optional<double> PageCountMetric::valueOf(const models::BookInfo& book) const {
    if (book.bookType != models::PaperBook::kTypeName) {
        return std::nullopt;
    }

    return static_cast<double>(book.attributes.getInt("pageCount"));
}

std::optional<double> FileSizeMetric::valueOf(const models::BookInfo& book) const {
    if (book.bookType != models::ElectronicBook::kTypeName) {
        return std::nullopt;
    }

    return book.attributes.getDouble("fileSizeMb");
}

}
