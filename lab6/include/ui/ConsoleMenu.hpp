#pragma once

#include "common/Attributes.hpp"
#include "criteria/IBookCriteria.hpp"
#include "factories/IBookFactory.hpp"
#include "factories/ICriteriaFactory.hpp"
#include "models/BookInfo.hpp"
#include "services/IAuthorCommandService.hpp"
#include "services/IAuthorQueryService.hpp"
#include "services/IBookCommandService.hpp"
#include "services/IBookQueryService.hpp"
#include "services/IOrderCommandService.hpp"
#include "services/IOrderQueryService.hpp"
#include "ui/ConsoleInput.hpp"
#include "ui/IBookPrinter.hpp"

#include <memory>
#include <string>
#include <vector>

namespace bookstore::ui {

class ConsoleMenu {
private:
    services::IBookCommandService& bookCommands_;
    services::IBookQueryService& bookQueries_;
    services::IAuthorCommandService& authorCommands_;
    services::IAuthorQueryService& authorQueries_;
    services::IOrderCommandService& orderCommands_;
    services::IOrderQueryService& orderQueries_;
    const factories::IBookFactory& bookFactory_;
    const factories::ICriteriaFactory& criteriaFactory_;
    const IBookPrinter& bookPrinter_;
    ConsoleInput input_;

    void printBooks(const std::vector<models::BookInfo>& books) const;

    std::unique_ptr<criteria::IBookCriteria> promptLeafCriteria() const;
    std::unique_ptr<criteria::IBookCriteria> promptCriteria() const;

    void showBookById() const;
    void addBook();
    void updateBook();
    void removeBook();
    void searchBooks();
    void countBooks() const;
    void removeBooksByCriteria();
    void showBookStatistics() const;
    void showTopBooks() const;
    void booksMenu();

    void showAuthorById() const;
    void addAuthor();
    void updateAuthor();
    void removeAuthor();
    void authorsMenu();

    void showOrderById() const;
    void addOrder();
    void updateOrderQuantity();
    void removeOrder();
    void ordersMenu();

    bool handleError(const std::exception& exception) const;

public:
    ConsoleMenu(services::IBookCommandService& bookCommands,
        services::IBookQueryService& bookQueries,
        services::IAuthorCommandService& authorCommands,
        services::IAuthorQueryService& authorQueries,
        services::IOrderCommandService& orderCommands,
        services::IOrderQueryService& orderQueries,
        const factories::IBookFactory& bookFactory,
        const factories::ICriteriaFactory& criteriaFactory,
        const IBookPrinter& bookPrinter);

    void run();
};

}
