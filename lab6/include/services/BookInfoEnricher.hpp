#pragma once

#include "models/BookInfo.hpp"
#include "repositories/IAuthorReader.hpp"

namespace bookstore::services {

class BookInfoEnricher {
private:
    const repositories::IAuthorReader& authorRepository_;

public:
    explicit BookInfoEnricher(const repositories::IAuthorReader& authorRepository);

    models::BookInfo enrich(models::BookInfo book) const;
};

}
