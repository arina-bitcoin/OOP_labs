#include <iostream>
#include <memory>
#include <string>

#include "common/Attributes.hpp"
#include "criteria/AuthorCountryCriteria.hpp"
#include "criteria/IsbnCriteria.hpp"
#include "criteria/PriceRangeCriteria.hpp"
#include "criteria/TitleCriteria.hpp"
#include "factories/BookRegistry.hpp"
#include "factories/CriteriaComposerRegistry.hpp"
#include "factories/CriteriaComposers.hpp"
#include "factories/CriteriaConfiguration.hpp"
#include "factories/CriteriaRegistry.hpp"
#include "models/Author.hpp"
#include "models/Book.hpp"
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
#include "ui/AuthorsMenu.hpp"
#include "ui/BooksMenu.hpp"
#include "ui/ConsoleBookPrinter.hpp"
#include "ui/ConsoleMenu.hpp"
#include "ui/CriteriaPrompter.hpp"
#include "ui/OrdersMenu.hpp"

namespace {

void registerBookTypes(bookstore::factories::BookRegistry& bookRegistry) {
    using bookstore::common::FieldKind;
    using bookstore::models::ElectronicBook;
    using bookstore::models::PaperBook;

    bookRegistry.registerBookType(std::string(PaperBook::kTypeName),
        [](const bookstore::common::Attributes& attributes) {
            return std::make_unique<PaperBook>(PaperBook::fromAttributes(attributes));
        },
        {{PaperBook::kPageCountKey, "Page count: ", FieldKind::Int},
            {PaperBook::kCoverTypeKey, "Cover type: ", FieldKind::String}});

    bookRegistry.registerBookType(std::string(ElectronicBook::kTypeName),
        [](const bookstore::common::Attributes& attributes) {
            return std::make_unique<ElectronicBook>(ElectronicBook::fromAttributes(attributes));
        },
        {{ElectronicBook::kFileFormatKey, "File format: ", FieldKind::String},
            {ElectronicBook::kFileSizeMbKey, "File size (MB): ", FieldKind::Double}});
}

void registerCriteria(bookstore::factories::CriteriaRegistry& criteriaRegistry,
    const bookstore::repositories::AuthorRepository& authorRepository) {
    using bookstore::common::FieldKind;

    criteriaRegistry.registerCriteria(std::string(bookstore::criteria::IsbnCriteria::kKey),
        [](const bookstore::common::Attributes& params) {
            return std::make_unique<bookstore::criteria::IsbnCriteria>(
                params.getString(bookstore::criteria::IsbnCriteria::kIsbnParamKey));
        },
        {{bookstore::criteria::IsbnCriteria::kIsbnParamKey, "ISBN: ", FieldKind::String}});

    criteriaRegistry.registerCriteria(std::string(bookstore::criteria::TitleCriteria::kKey),
        [](const bookstore::common::Attributes& params) {
            return std::make_unique<bookstore::criteria::TitleCriteria>(
                params.getString(bookstore::criteria::TitleCriteria::kTitleParamKey));
        },
        {{bookstore::criteria::TitleCriteria::kTitleParamKey, "Title substring: ", FieldKind::String}});

    criteriaRegistry.registerCriteria(std::string(bookstore::criteria::PriceRangeCriteria::kKey),
        [](const bookstore::common::Attributes& params) {
            return std::make_unique<bookstore::criteria::PriceRangeCriteria>(
                params.getDouble(bookstore::criteria::PriceRangeCriteria::kMinPriceParamKey),
                params.getDouble(bookstore::criteria::PriceRangeCriteria::kMaxPriceParamKey));
        },
        {{bookstore::criteria::PriceRangeCriteria::kMinPriceParamKey, "Min price: ", FieldKind::Double},
            {bookstore::criteria::PriceRangeCriteria::kMaxPriceParamKey, "Max price: ", FieldKind::Double}});

    criteriaRegistry.registerCriteria(std::string(bookstore::criteria::AuthorCountryCriteria::kKey),
        [&authorRepository](const bookstore::common::Attributes& params) {
            return std::make_unique<bookstore::criteria::AuthorCountryCriteria>(
                params.getString(bookstore::criteria::AuthorCountryCriteria::kCountryParamKey), authorRepository);
        },
        {{bookstore::criteria::AuthorCountryCriteria::kCountryParamKey, "Author country: ", FieldKind::String}});
}

void registerCriteriaComposers(bookstore::factories::CriteriaComposerRegistry& composerRegistry) {
    namespace factories = bookstore::factories;

    composerRegistry.registerComposer("and", std::make_unique<factories::AndCriteriaComposer>());
    composerRegistry.registerComposer("or", std::make_unique<factories::OrCriteriaComposer>());
    composerRegistry.registerComposer("not", std::make_unique<factories::NotCriteriaComposer>());
    composerRegistry.registerComposer("oneOf", std::make_unique<factories::OneOfCriteriaComposer>());
}

}

int main() {
    try {
        bookstore::repositories::BookRepository bookRepository;
        bookstore::repositories::AuthorRepository authorRepository;
        bookstore::repositories::OrderRepository orderRepository;
        bookstore::factories::BookRegistry bookRegistry;
        bookstore::factories::CriteriaRegistry criteriaRegistry;
        bookstore::factories::CriteriaComposerRegistry composerRegistry;

        registerBookTypes(bookRegistry);
        registerCriteria(criteriaRegistry, authorRepository);
        registerCriteriaComposers(composerRegistry);
        bookstore::factories::validateCriteriaConfiguration(criteriaRegistry, composerRegistry);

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

        bookstore::ui::CriteriaPrompter criteriaPrompter(criteriaRegistry, composerRegistry);
        bookstore::ui::BooksMenu booksMenu(bookCommands, bookQueries, bookRegistry, bookPrinter, criteriaPrompter);
        bookstore::ui::AuthorsMenu authorsMenu(authorCommands, authorQueries);
        bookstore::ui::OrdersMenu ordersMenu(orderCommands, orderQueries);

        bookstore::ui::ConsoleMenu menu(booksMenu, authorsMenu, ordersMenu);

        menu.run();
    } catch (const std::exception& exception) {
        std::cerr << "Fatal error: " << exception.what() << '\n';
        return 1;
    }

    return 0;
}
