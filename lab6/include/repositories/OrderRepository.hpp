#pragma once

#include "repositories/IOrderRepository.hpp"

#include <map>
#include <optional>
#include <vector>

namespace bookstore::repositories {

class OrderRepository : public IOrderRepository {
private:
    std::map<int, models::Order> orders_;

public:
    void add(const models::Order& order) override;
    std::optional<models::Order> findById(int id) const override;
    std::vector<models::Order> findAll() const override;
    std::vector<models::Order> findByBookId(int bookId) const override;
    bool update(const models::Order& order) override;
    bool remove(int id) override;
};

}
