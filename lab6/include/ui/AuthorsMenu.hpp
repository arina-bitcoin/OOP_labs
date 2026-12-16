#pragma once

#include "services/IAuthorCommandService.hpp"
#include "services/IAuthorQueryService.hpp"
#include "ui/ConsoleInput.hpp"

namespace bookstore::ui {

class AuthorsMenu {
private:
    services::IAuthorCommandService& authorCommands_;
    services::IAuthorQueryService& authorQueries_;
    ConsoleInput input_;

    void showAllAuthors() const;
    void showAuthorById() const;
    void addAuthor();
    void updateAuthor();
    void removeAuthor();

public:
    AuthorsMenu(services::IAuthorCommandService& authorCommands, services::IAuthorQueryService& authorQueries);

    void run();
};

}
