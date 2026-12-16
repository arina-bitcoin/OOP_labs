#pragma once

#include "criteria/IBookCriteria.hpp"

#include <string>
#include <string_view>

namespace bookstore::criteria {

class PriceRangeCriteria : public IBookCriteria {
public:
    static constexpr std::string_view kKey = "priceRange";
    inline static const std::string kMinPriceParamKey = "minPrice";
    inline static const std::string kMaxPriceParamKey = "maxPrice";

private:
    const double minPrice_;
    const double maxPrice_;

public:
    PriceRangeCriteria(double minPrice, double maxPrice);

    bool matches(const models::BookInfo& book) const override;
};

}
