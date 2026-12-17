#pragma once

#include "factories/IBookTypeCatalog.hpp"
#include "models/BookInfo.hpp"
#include "services/IBookCommandService.hpp"
#include "services/IBookQueryService.hpp"
#include "ui/ConsoleInput.hpp"
#include "ui/CriteriaPrompter.hpp"
#include "ui/IBookPrinter.hpp"

#include <string>
#include <vector>

namespace bookstore::ui {

class BooksMenu {
private:
    services::IBookCommandService& bookCommands_;
    services::IBookQueryService& bookQueries_;
    const factories::IBookTypeCatalog& bookTypes_;
    const IBookPrinter& bookPrinter_;
    const CriteriaPrompter& criteriaPrompter_;
    ConsoleInput input_;

    void printBooks(const std::vector<models::BookInfo>& books) const;
    std::string readBookType() const;
    std::string readMetricKey() const;

    void showBookById() const;
    void addBook();
    void updateBook();
    void removeBook();
    void searchBooks();
    void countBooks() const;
    void removeBooksByCriteria();
    void showBookStatistics() const;
    void showTopBooks() const;

public:
    BooksMenu(services::IBookCommandService& bookCommands,
        services::IBookQueryService& bookQueries,
        const factories::IBookTypeCatalog& bookTypes,
        const IBookPrinter& bookPrinter,
        const CriteriaPrompter& criteriaPrompter);

    void run();
};

}
