#include "drink.h"
#include "ingredients.h"

Drink::Drink() : spirits(), mixers(), sweeteners(), garnishes() {
    flavorProfile["sour"] = 0;
    flavorProfile["bitter"] = 0;
    flavorProfile["strong"] = 0;
    flavorProfile["sweet"] = 0;
    flavorProfile["fruity"] = 0;
}

void Drink::addSpirit(Spirit spirit, int quantity){
    spirits[spirit] = quantity;
}

void Drink::addMixer(Mixer mixer, int quantity) {
    mixers[mixer] = quantity;
}

void Drink::addSweetener(Sweetener sweetener, int quantity) {
    sweeteners[sweetener] = quantity;
}

void Drink::addGarnish(Garnish garnish, bool isAdded) {
    garnishes[garnish] = isAdded;
}
