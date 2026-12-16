#pragma once

#include "criteria/IBookCriteria.hpp"

#include <string>
#include <string_view>

namespace bookstore::criteria {

class IsbnCriteria : public IBookCriteria {
public:
    static constexpr std::string_view kKey = "isbn";
    inline static const std::string kIsbnParamKey = "isbn";

private:
    const std::string isbn_;

public:
    explicit IsbnCriteria(std::string isbn);

    bool matches(const models::BookInfo& book) const override;
};

}
