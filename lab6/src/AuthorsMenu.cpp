#include "ui/AuthorsMenu.hpp"

#include <iostream>
#include <string>

#include "models/Author.hpp"
#include "ui/MenuErrorHandler.hpp"

namespace bookstore::ui {

AuthorsMenu::AuthorsMenu(services::IAuthorCommandService& authorCommands, services::IAuthorQueryService& authorQueries)
    : authorCommands_(authorCommands), authorQueries_(authorQueries) {}

void AuthorsMenu::showAllAuthors() const {
    for (const auto& author : authorQueries_.getAllAuthors()) {
        std::cout << "ID: " << author.getId() << " | " << author.getFullName() << " | " << author.getCountry() << '\n';
    }
}

void AuthorsMenu::showAuthorById() const {
    const int id = input_.readInt("Author ID: ");
    const auto author = authorQueries_.getAuthorById(id);

    if (!author.has_value()) {
        std::cout << "Author not found\n";
        return;
    }

    std::cout << "ID: " << author->getId() << '\n'
              << "Name: " << author->getFullName() << '\n'
              << "Country: " << author->getCountry() << '\n';
}

void AuthorsMenu::addAuthor() {
    const int id = input_.readInt("Author ID: ");
    const std::string firstName = input_.readString("First name: ");
    const std::string lastName = input_.readString("Last name: ");
    const std::string country = input_.readString("Country: ");

    authorCommands_.addAuthor(models::Author(id, firstName, lastName, country));
    std::cout << "Author added successfully.\n";
}

void AuthorsMenu::updateAuthor() {
    const int id = input_.readInt("Author ID to update: ");
    const std::string firstName = input_.readString("First name: ");
    const std::string lastName = input_.readString("Last name: ");
    const std::string country = input_.readString("Country: ");

    if (authorCommands_.updateAuthor(models::Author(id, firstName, lastName, country))) {
        std::cout << "Author updated successfully.\n";
    } else {
        std::cout << "Author not found\n";
    }
}

void AuthorsMenu::removeAuthor() {
    const int id = input_.readInt("Author ID to remove: ");

    if (authorCommands_.removeAuthor(id)) {
        std::cout << "Author removed successfully\n";
    } else {
        std::cout << "Author not found\n";
    }
}

void AuthorsMenu::run() {
    while (true) {
        std::cout << "\nAUTHORS\n"
                  << "1. Show all authors\n"
                  << "2. Show author by ID\n"
                  << "3. Add author\n"
                  << "4. Update author\n"
                  << "5. Remove author\n"
                  << "0. Back\n";

        try {
            const int choice = input_.readInt("Choose: ");

            switch (choice) {
                case 1:
                    showAllAuthors();
                    break;
                case 2:
                    showAuthorById();
                    break;
                case 3:
                    addAuthor();
                    break;
                case 4:
                    updateAuthor();
                    break;
                case 5:
                    removeAuthor();
                    break;
                case 0:
                    return;
                default:
                    std::cout << "Unknown menu option\n";
            }
        } catch (const std::exception& exception) {
            if (reportMenuError(exception)) {
                return;
            }
        }
    }
}

}
