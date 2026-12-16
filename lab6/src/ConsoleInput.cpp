#include "ui/ConsoleInput.hpp"

#include <iostream>
#include <limits>
#include <stdexcept>
#include <string>
#include <vector>

namespace bookstore::ui {

int ConsoleInput::readInt(const std::string& message) const {
    int value{};

    while (true) {
        std::cout << message;

        if (std::cin >> value) {
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            return value;
        }

        if (std::cin.eof()) {
            throw std::runtime_error("Unexpected end of input");
        }

        std::cout << "Invalid input. Try again.\n";
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
}

double ConsoleInput::readDouble(const std::string& message) const {
    double value{};

    while (true) {
        std::cout << message;

        if (std::cin >> value) {
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

            if (value >= 0.0) {
                return value;
            }
        } else {
            if (std::cin.eof()) {
                throw std::runtime_error("Unexpected end of input");
            }

            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        }

        std::cout << "Invalid input. Try again.\n";
    }
}

std::string ConsoleInput::readString(const std::string& message) const {
    std::cout << message;

    std::string value;
    if (!std::getline(std::cin, value)) {
        throw std::runtime_error("Unexpected end of input");
    }

    return value;
}

common::Attributes ConsoleInput::readAttributes(const std::vector<common::FieldDescriptor>& fields) const {
    common::Attributes attributes;

    for (const auto& field : fields) {
        switch (field.kind) {
            case common::FieldKind::Int:
                attributes.set(field.key, readInt(field.prompt));
                break;
            case common::FieldKind::Double:
                attributes.set(field.key, readDouble(field.prompt));
                break;
            case common::FieldKind::String:
                attributes.set(field.key, readString(field.prompt));
                break;
        }
    }

    return attributes;
}

}
