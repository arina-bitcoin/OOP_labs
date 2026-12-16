#pragma once

#include <string>

namespace bookstore::common {

enum class FieldKind {
    Int,
    Double,
    String,
};

struct FieldDescriptor {
    std::string key;
    std::string prompt;
    FieldKind kind;
};

}
