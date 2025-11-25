#include "customer.h"
#include "drink.h"

Customer::Customer(Drink* drink) {
    perferredDrink = drink;
}

Customer::Customer(int tart, int sweet, int bitter, int fruity, int strong) {
    perferredDrink = nullptr;
    characteristics["tart"] = tart;
    characteristics["sweet"] = sweet;
    characteristics["bitter"] = bitter;
    characteristics["fruity"] = fruity;
    characteristics["strong"] = strong;
}

void Customer::updateCharacteristics() {
    characteristics["tart"] = perferredDrink->flavorProfile["tart"];
    characteristics["sweet"] = perferredDrink->flavorProfile["sweet"];
    characteristics["bitter"] = perferredDrink->flavorProfile["bitter"];
    characteristics["fruity"] = perferredDrink->flavorProfile["fruity"];
    characteristics["strong"] = perferredDrink->flavorProfile["strong"];
}
