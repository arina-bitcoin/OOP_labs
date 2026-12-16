#include "ui/MenuErrorHandler.hpp"

#include <exception>
#include <iostream>

namespace bookstore::ui {

bool reportMenuError(const std::exception& exception) {
    std::cout << "Error: " << exception.what() << '\n';
    return std::cin.eof();
}

}
