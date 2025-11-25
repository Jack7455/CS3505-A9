#ifndef RECIPEBOOK_H
#define RECIPEBOOK

#include <vector>
#include "recipe.h"

class RecipeBook {
public:
    std::vector<Recipe> recipes;

    RecipeBook();
    void addRecipe(Drink *drink, std::string name, std::string ingredients);
    void nextRecipe();
    void previousRecipe();

private:
    int index;
    int totalRecipes;
};

#endif // RECIPEBOOK_H
