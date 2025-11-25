#include "recipe.h"
#include <string>

Recipe::Recipe(Drink *_drink, std::string _name, std::string _ingredients) : drink(_drink), name(_name), ingredients(_ingredients) {};
