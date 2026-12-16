#pragma once

#include "repositories/IAuthorRepository.hpp"

#include <map>
#include <optional>
#include <vector>

namespace bookstore::repositories {

class AuthorRepository : public IAuthorRepository {
private:
    std::map<int, models::Author> authors_;

public:
    void add(const models::Author& author) override;
    std::optional<models::Author> findById(int id) const override;
    std::vector<models::Author> findAll() const override;
    bool update(const models::Author& author) override;
    bool remove(int id) override;
};

}
