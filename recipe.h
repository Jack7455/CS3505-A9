#ifndef RECIPE_H
#define RECIPE_H

#include "drink.h"

class Recipe {
public:
    const Drink *drink;
    const std::string name;
    const std::string ingredients;

    Recipe(Drink *drink, std::string name, std::string ingredients);
};

#endif // RECIPE_H
