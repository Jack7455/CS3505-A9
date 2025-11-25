#include "recipebook.h"

RecipeBook::RecipeBook() : recipes(), index(0), totalRecipes(0){};

void RecipeBook::addRecipe(Drink *drink, std::string name, std::string ingredients) {
    Recipe recipe(drink, name, ingredients);
    recipes.push_back(recipe);
    totalRecipes += 1;
}

void RecipeBook::nextRecipe() {
    if (index < totalRecipes)
        index++;
}

void RecipeBook::previousRecipe() {
    if (index > 0)
        index--;
}
