#pragma once

#include "repositories/IBookRepository.hpp"

#include <map>
#include <memory>
#include <optional>
#include <vector>

namespace bookstore::repositories {

class BookRepository : public IBookRepository {
private:
    std::map<int, std::unique_ptr<models::Book>> books_;

    static models::BookInfo toInfo(const models::Book& book);

public:
    void add(std::unique_ptr<models::Book> book) override;
    std::optional<models::BookInfo> findById(int id) const override;
    std::vector<models::BookInfo> findAll() const override;
    bool update(std::unique_ptr<models::Book> book) override;
    bool remove(int id) override;
};

}
