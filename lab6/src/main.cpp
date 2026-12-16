#include <iostream>
#include <memory>
#include <string>

#include "common/Attributes.hpp"
#include "criteria/AuthorCountryCriteria.hpp"
#include "criteria/IsbnCriteria.hpp"
#include "criteria/PriceRangeCriteria.hpp"
#include "criteria/TitleCriteria.hpp"
#include "factories/BookRegistry.hpp"
#include "factories/CriteriaRegistry.hpp"
#include "models/Author.hpp"
#include "models/ElectronicBook.hpp"
#include "models/PaperBook.hpp"
#include "repositories/AuthorRepository.hpp"
#include "repositories/BookRepository.hpp"
#include "repositories/OrderRepository.hpp"
#include "services/AuthorCommandService.hpp"
#include "services/AuthorQueryService.hpp"
#include "services/BookCommandService.hpp"
#include "services/BookMetrics.hpp"
#include "services/BookQueryService.hpp"
#include "services/OrderCommandService.hpp"
#include "services/OrderQueryService.hpp"
#include "ui/ConsoleBookPrinter.hpp"
#include "ui/ConsoleMenu.hpp"

namespace {

void registerBookTypes(bookstore::factories::BookRegistry& bookRegistry) {
    using bookstore::common::FieldKind;

    bookRegistry.registerBookType(std::string(bookstore::models::PaperBook::kTypeName),
        [](const bookstore::common::Attributes& attributes) {
            return std::make_unique<bookstore::models::PaperBook>(
                bookstore::models::PaperBook::fromAttributes(attributes));
        },
        {{"pageCount", "Page count: ", FieldKind::Int}, {"coverType", "Cover type: ", FieldKind::String}});

    bookRegistry.registerBookType(std::string(bookstore::models::ElectronicBook::kTypeName),
        [](const bookstore::common::Attributes& attributes) {
            return std::make_unique<bookstore::models::ElectronicBook>(
                bookstore::models::ElectronicBook::fromAttributes(attributes));
        },
        {{"fileFormat", "File format: ", FieldKind::String}, {"fileSizeMb", "File size (MB): ", FieldKind::Double}});
}

void registerCriteria(bookstore::factories::CriteriaRegistry& criteriaRegistry,
    const bookstore::repositories::AuthorRepository& authorRepository) {
    using bookstore::common::FieldKind;

    criteriaRegistry.registerCriteria(std::string(bookstore::criteria::IsbnCriteria::kKey),
        [](const bookstore::common::Attributes& params) {
            return std::make_unique<bookstore::criteria::IsbnCriteria>(params.getString("isbn"));
        },
        {{"isbn", "ISBN: ", FieldKind::String}});

    criteriaRegistry.registerCriteria(std::string(bookstore::criteria::TitleCriteria::kKey),
        [](const bookstore::common::Attributes& params) {
            return std::make_unique<bookstore::criteria::TitleCriteria>(params.getString("title"));
        },
        {{"title", "Title substring: ", FieldKind::String}});

    criteriaRegistry.registerCriteria(std::string(bookstore::criteria::PriceRangeCriteria::kKey),
        [](const bookstore::common::Attributes& params) {
            return std::make_unique<bookstore::criteria::PriceRangeCriteria>(
                params.getDouble("minPrice"), params.getDouble("maxPrice"));
        },
        {{"minPrice", "Min price: ", FieldKind::Double}, {"maxPrice", "Max price: ", FieldKind::Double}});

    criteriaRegistry.registerCriteria(std::string(bookstore::criteria::AuthorCountryCriteria::kKey),
        [&authorRepository](const bookstore::common::Attributes& params) {
            return std::make_unique<bookstore::criteria::AuthorCountryCriteria>(
                params.getString("country"), authorRepository);
        },
        {{"country", "Author country: ", FieldKind::String}});
}

}

int main() {
    try {
        bookstore::repositories::BookRepository bookRepository;
        bookstore::repositories::AuthorRepository authorRepository;
        bookstore::repositories::OrderRepository orderRepository;
        bookstore::factories::BookRegistry bookRegistry;
        bookstore::factories::CriteriaRegistry criteriaRegistry;

        registerBookTypes(bookRegistry);
        registerCriteria(criteriaRegistry, authorRepository);

        authorRepository.add(bookstore::models::Author(1, "J.R.R.", "Tolkien", "United Kingdom"));
        authorRepository.add(bookstore::models::Author(2, "Robert", "Martin", "USA"));

        bookstore::services::BookCommandService bookCommands(
            bookRepository, bookRegistry, authorRepository, orderRepository);
        bookstore::services::BookQueryService bookQueries(bookRepository, authorRepository);
        bookQueries.registerMetric("price", std::make_unique<bookstore::services::PriceMetric>());
        bookQueries.registerMetric("pages", std::make_unique<bookstore::services::PageCountMetric>());
        bookQueries.registerMetric("fileSize", std::make_unique<bookstore::services::FileSizeMetric>());

        bookstore::services::AuthorCommandService authorCommands(authorRepository, bookRepository);
        bookstore::services::AuthorQueryService authorQueries(authorRepository);
        bookstore::services::OrderCommandService orderCommands(orderRepository, bookRepository);
        bookstore::services::OrderQueryService orderQueries(orderRepository);
        bookstore::ui::ConsoleBookPrinter bookPrinter;

        bookstore::ui::ConsoleMenu menu(bookCommands,
            bookQueries,
            authorCommands,
            authorQueries,
            orderCommands,
            orderQueries,
            bookRegistry,
            criteriaRegistry,
            bookPrinter);

        menu.run();
    } catch (const std::exception& exception) {
        std::cerr << "Fatal error: " << exception.what() << '\n';
        return 1;
    }

    return 0;
}
