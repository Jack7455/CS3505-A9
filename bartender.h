#ifndef BARTENDER_H
#define BARTENDER_H

#include "customer.h"
#include "drink.h"
#include "ingredients.h"
#include <map>
#include <string>

class Bartender {
public:
    Customer *customer;
    Drink *drink;

    Bartender();
    void newCustomer(Drink *drink);
    void newCustomer(int tart, int sweet, int bitter, int fruity, int strong);
    void newDrink();
    int serveCustomer();
    void addIngredient(Spirit spirit, int quantity);
    void addIngredient(Mixer mixer, int quantity);
    void addIngredient(Sweetener sweetener, int quantity);
    void addIngredient(Garnish garnish, bool isAdded);
    void makeFlavorProfile(Drink *drink);

private:
    std::map<Spirit, std::map<std::string, int>> spiritFlavorMap;
    std::map<Mixer, std::map<std::string, int>> mixerFlavorMap;
    std::map<Sweetener, std::map<std::string, int>> sweetenerFlavorMap;
    std::map<Garnish, std::map<std::string, int>> garnishFlavorMap;

    void buildFlavorMaps();
};

#endif // BARTENDER_H
