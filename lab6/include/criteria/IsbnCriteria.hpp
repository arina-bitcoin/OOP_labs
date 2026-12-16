#pragma once

#include "criteria/IBookCriteria.hpp"

#include <string>

namespace bookstore::criteria {

class IsbnCriteria : public IBookCriteria {
private:
    std::string isbn_;

public:
    explicit IsbnCriteria(std::string isbn);

    bool matches(const models::Book& book) const override;
};

}
