#pragma once

#include "repositories/IBookRepository.hpp"

#include <map>
#include <memory>
#include <vector>

namespace bookstore::repositories {

class BookRepository : public IBookRepository {
private:
    std::map<int, std::unique_ptr<models::Book>> books_;

public:
    void add(std::unique_ptr<models::Book> book) override;
    const models::Book* findById(int id) const override;
    std::vector<const models::Book*> findAll() const override;
    bool update(std::unique_ptr<models::Book> book) override;
    bool remove(int id) override;
};

}
