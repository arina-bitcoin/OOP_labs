#pragma once

#include "criteria/IBookCriteria.hpp"

#include <string>
#include <string_view>

namespace bookstore::criteria {

class TitleCriteria : public IBookCriteria {
public:
    static constexpr std::string_view kKey = "title";
    inline static const std::string kTitleParamKey = "title";

private:
    const std::string title_;

public:
    explicit TitleCriteria(std::string title);

    bool matches(const models::BookInfo& book) const override;
};

}
