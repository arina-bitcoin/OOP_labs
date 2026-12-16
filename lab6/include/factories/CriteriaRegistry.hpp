#pragma once

#include "criteria/IBookCriteria.hpp"

#include <functional>
#include <map>
#include <memory>
#include <string>

namespace bookstore::factories {

class CriteriaRegistry {
public:
    using CriteriaCreator = std::function<std::unique_ptr<criteria::IBookCriteria>(const std::string&)>;

private:
    std::map<std::string, CriteriaCreator> creators_;

public:
    void registerCriteria(std::string key, CriteriaCreator creator);

    std::unique_ptr<criteria::IBookCriteria> create(const std::string& key, const std::string& value) const;
};

}
