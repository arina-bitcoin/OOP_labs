#include <iostream>
#include <memory>
#include <string>

#include "criteria/IsbnCriteria.hpp"
#include "criteria/TitleCriteria.hpp"
#include "factories/BookRegistry.hpp"
#include "factories/CriteriaRegistry.hpp"
#include "models/Author.hpp"
#include "models/ElectronicBook.hpp"
#include "models/PaperBook.hpp"
#include "repositories/AuthorRepository.hpp"
#include "repositories/BookRepository.hpp"
#include "services/BookCommandService.hpp"
#include "services/BookQueryService.hpp"
#include "ui/ConsoleMenu.hpp"

namespace {

void registerBookTypes(bookstore::factories::BookRegistry& bookRegistry) {
    bookRegistry.registerBookType("paper", [](const bookstore::factories::BookData& data) {
        return std::make_unique<bookstore::models::PaperBook>(
            data.id, data.isbn, data.title, data.authorId, data.price, data.pageCount, data.coverType);
    });

    bookRegistry.registerBookType("electronic", [](const bookstore::factories::BookData& data) {
        return std::make_unique<bookstore::models::ElectronicBook>(
            data.id, data.isbn, data.title, data.authorId, data.price, data.fileFormat, data.fileSizeMb);
    });
}

void registerCriteria(bookstore::factories::CriteriaRegistry& criteriaRegistry) {
    criteriaRegistry.registerCriteria(
        "isbn", [](const std::string& value) { return std::make_unique<bookstore::criteria::IsbnCriteria>(value); });

    criteriaRegistry.registerCriteria(
        "title", [](const std::string& value) { return std::make_unique<bookstore::criteria::TitleCriteria>(value); });
}

}

int main() {
    try {
        bookstore::repositories::BookRepository bookRepository;
        bookstore::repositories::AuthorRepository authorRepository;
        bookstore::factories::BookRegistry bookRegistry;
        bookstore::factories::CriteriaRegistry criteriaRegistry;

        registerBookTypes(bookRegistry);
        registerCriteria(criteriaRegistry);

        authorRepository.add(bookstore::models::Author(1, "J.R.R.", "Tolkien", "United Kingdom"));
        authorRepository.add(bookstore::models::Author(2, "Robert", "Martin", "USA"));

        bookstore::services::BookCommandService commandService(bookRepository, bookRegistry, criteriaRegistry);
        bookstore::services::BookQueryService queryService(bookRepository, criteriaRegistry);
        bookstore::ui::ConsoleMenu menu(commandService, queryService);

        menu.run();
    } catch (const std::exception& exception) {
        std::cerr << "Fatal error: " << exception.what() << '\n';
        return 1;
    }

    return 0;
}
