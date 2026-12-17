#pragma once

#include "factories/ICriteriaComposer.hpp"
#include "factories/ICriteriaFactory.hpp"

namespace bookstore::factories {

void validateCriteriaConfiguration(const ICriteriaFactory& criteriaFactory, const ICriteriaComposerCatalog& composers);

}
