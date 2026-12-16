#pragma once

#include "criteria/IBookCriteria.hpp"
#include "repositories/IAuthorReader.hpp"

#include <set>
#include <string>
#include <string_view>

namespace bookstore::criteria {

class AuthorCountryCriteria : public IBookCriteria {
public:
    static constexpr std::string_view kKey = "authorCountry";
    inline static const std::string kCountryParamKey = "country";

private:
    const std::string country_;
    std::set<int> authorIds_;

public:
    AuthorCountryCriteria(std::string country, const repositories::IAuthorReader& authorRepository);

    bool matches(const models::BookInfo& book) const override;
};

}
