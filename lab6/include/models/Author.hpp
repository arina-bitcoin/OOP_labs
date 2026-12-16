#pragma once

#include <string>

namespace bookstore::models {

class Author {
private:
    int id_{0};
    std::string firstName_;
    std::string lastName_;
    std::string country_;

public:
    Author(int id, std::string firstName, std::string lastName, std::string country);

    int getId() const noexcept;
    const std::string& getFirstName() const noexcept;
    const std::string& getLastName() const noexcept;
    std::string getFullName() const;
    const std::string& getCountry() const noexcept;
};

}
