#pragma once

#include "criteria/IBookCriteria.hpp"

#include <string>

namespace bookstore::criteria {

class TitleCriteria : public IBookCriteria {
private:
    std::string title_;

public:
    explicit TitleCriteria(std::string title);

    bool matches(const models::Book& book) const override;
};

}
