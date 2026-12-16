#include "services/BookMetrics.hpp"

#include "models/ElectronicBook.hpp"
#include "models/PaperBook.hpp"

namespace bookstore::services {

std::optional<double> PriceMetric::valueOf(const models::BookInfo& book) const {
    return book.price;
}

std::optional<double> PageCountMetric::valueOf(const models::BookInfo& book) const {
    if (book.attributes.entries().count(models::PaperBook::kPageCountKey) == 0) {
        return std::nullopt;
    }

    return static_cast<double>(book.attributes.getInt(models::PaperBook::kPageCountKey));
}

std::optional<double> FileSizeMetric::valueOf(const models::BookInfo& book) const {
    if (book.attributes.entries().count(models::ElectronicBook::kFileSizeMbKey) == 0) {
        return std::nullopt;
    }

    return book.attributes.getDouble(models::ElectronicBook::kFileSizeMbKey);
}

}
