#pragma once

#include "services/BookCommandService.hpp"
#include "services/BookQueryService.hpp"

#include <string>

namespace bookstore::ui {

class ConsoleMenu {
private:
    services::BookCommandService& commandService_;
    services::BookQueryService& queryService_;

    int readInt(const std::string& message) const;
    double readDouble(const std::string& message) const;
    std::string readString(const std::string& message) const;

    void showBooks() const;
    void addBook();
    void removeBook();
    void searchBooks();
    void showStatistics() const;
    void showTopBooks() const;

public:
    ConsoleMenu(services::BookCommandService& commandService, services::BookQueryService& queryService);

    void run();
};

}
