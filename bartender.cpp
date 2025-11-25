#include "bartender.h"
#include "customer.h"
#include "drink.h"

Bartender::Bartender() {
    buildFlavorMaps();
    drink = new Drink();
    customer = nullptr;
}

void Bartender::newCustomer(Drink *drink) {
    customer = new Customer(drink);
}

void Bartender::newCustomer(int tart, int sweet, int bitter, int fruity, int strong) {
    customer = new Customer(tart, sweet, bitter, fruity, strong);
}

void Bartender::newDrink() {
    drink = new Drink();
}

void Bartender::addIngredient(Spirit spirit, int quantity) {
    drink->addSpirit(spirit, quantity);
}

void Bartender::addIngredient(Mixer mixer, int quantity) {
    drink->addMixer(mixer, quantity);
}

void Bartender::addIngredient(Sweetener sweetener, int quantity) {
    drink->addSweetener(sweetener, quantity);
}

void Bartender::addIngredient(Garnish garnish, bool isAdded) {
    drink->addGarnish(garnish, isAdded);
}

int Bartender::serveCustomer() {
    if(!customer)
        return 0;

    int score = 0;

    makeFlavorProfile(drink);

    if(customer->perferredDrink) {
        makeFlavorProfile(customer->perferredDrink);
        customer->updateCharacteristics();
    }

    if (drink->flavorProfile["tart"] <= customer->characteristics["tart"])
        score += drink->flavorProfile["tart"];

    if (drink->flavorProfile["bitter"] <= customer->characteristics["bitter"])
        score += drink->flavorProfile["bitter"];

    if (drink->flavorProfile["sweet"] <= customer->characteristics["sweet"])
        score += drink->flavorProfile["sweet"];

    if (drink->flavorProfile["fruity"] <= customer->characteristics["fruity"])
        score += drink->flavorProfile["fruity"];

    if (drink->flavorProfile["strong"] <= customer->characteristics["strong"])
        score += drink->flavorProfile["strong"];

    return score;
}

void Bartender::makeFlavorProfile(Drink *drink) {
    for(const auto& [spirit, amount] : drink->spirits) {
        for(const auto& [flavor, flavorStrength] : spiritFlavorMap[spirit]) {
            drink->flavorProfile[flavor] += flavorStrength * amount;
        }
    }

    for(const auto& [mixer, amount] : drink->mixers) {
        for(const auto& [flavor, flavorStrength] : mixerFlavorMap[mixer]) {
            drink->flavorProfile[flavor] += flavorStrength * amount;
        }
    }

    for(const auto& [sweetener, amount] : drink->sweeteners) {
        for(const auto& [flavor, flavorStrength] : sweetenerFlavorMap[sweetener]) {
            drink->flavorProfile[flavor] += flavorStrength * amount;
        }
    }

    for(const auto& [garnish, isAdded] : drink->garnishes) {
        if(isAdded) {
            for(const auto& [flavor, flavorStrength] : garnishFlavorMap[garnish]) {
                drink->flavorProfile[flavor] += flavorStrength;
            }
        }
    }
}

void Bartender::buildFlavorMaps() {
    spiritFlavorMap[Spirit::Whiskey]["strong"] = 3;
    spiritFlavorMap[Spirit::Whiskey]["bitter"] = 2;

    spiritFlavorMap[Spirit::Gin]["strong"] = 2;
    spiritFlavorMap[Spirit::Gin]["bitter"] = 1;

    spiritFlavorMap[Spirit::Tequila]["strong"] = 2;
    spiritFlavorMap[Spirit::Tequila]["bitter"] = 1;

    spiritFlavorMap[Spirit::Vodka]["strong"] = 1;
    spiritFlavorMap[Spirit::Vodka]["bitter"] = 1;

    mixerFlavorMap[Mixer::ClubSoda]["sweet"] = 1;

    mixerFlavorMap[Mixer::Sprite]["sweet"] = 2;
    mixerFlavorMap[Mixer::Sprite]["fruity"] = 1;

    mixerFlavorMap[Mixer::Coke]["sweet"] = 3;

    mixerFlavorMap[Mixer::GingerBeer]["sweet"] = 1;
    mixerFlavorMap[Mixer::GingerBeer]["tart"] = 1;

    mixerFlavorMap[Mixer::CranberryJuice]["sweet"] = 3;
    mixerFlavorMap[Mixer::CranberryJuice]["fruity"] = 2;
    mixerFlavorMap[Mixer::CranberryJuice]["tart"] = 1;


    mixerFlavorMap[Mixer::PineappleJuice]["sweet"] = 3;
    mixerFlavorMap[Mixer::PineappleJuice]["fruity"] = 3;

    mixerFlavorMap[Mixer::OrangeJuice]["sweet"] = 1;
    mixerFlavorMap[Mixer::OrangeJuice]["fruity"] = 3;
    mixerFlavorMap[Mixer::OrangeJuice]["tart"] = 1;

    mixerFlavorMap[Mixer::GrapefruitJuice]["sweet"] = 2;
    mixerFlavorMap[Mixer::GrapefruitJuice]["fruity"] = 2;
    mixerFlavorMap[Mixer::GrapefruitJuice]["bitter"] = 1;

    sweetenerFlavorMap[Sweetener::Grenadine]["sweet"] = 2;
    sweetenerFlavorMap[Sweetener::Grenadine]["tart"] = 1;
    sweetenerFlavorMap[Sweetener::Grenadine]["bitter"] = 1;
    sweetenerFlavorMap[Sweetener::Grenadine]["fruity"] = 1;

    sweetenerFlavorMap[Sweetener::Amaretto]["bitter"] = 1;
    sweetenerFlavorMap[Sweetener::Amaretto]["sweet"] = 2;
    sweetenerFlavorMap[Sweetener::Amaretto]["strong"] = 1;

    sweetenerFlavorMap[Sweetener::Maraschino]["bitter"] = 2;
    sweetenerFlavorMap[Sweetener::Maraschino]["fruity"] = 1;
    sweetenerFlavorMap[Sweetener::Maraschino]["sweet"] = 1;
    sweetenerFlavorMap[Sweetener::Maraschino]["strong"] = 1;

    sweetenerFlavorMap[Sweetener::Jagermeister]["strong"] = 2;
    sweetenerFlavorMap[Sweetener::Jagermeister]["bitter"] = 3;

    sweetenerFlavorMap[Sweetener::Coffee]["bitter"] = 3;

    sweetenerFlavorMap[Sweetener::CitrusBitters]["bitter"] = 2;
    sweetenerFlavorMap[Sweetener::CitrusBitters]["fruity"] = 2;

    garnishFlavorMap[Garnish::Lemon]["tart"] = 2;
    garnishFlavorMap[Garnish::Lemon]["fruity"] = 1;

    garnishFlavorMap[Garnish::Lime]["tart"] = 1;
    garnishFlavorMap[Garnish::Lime]["fruity"] = 2;

    garnishFlavorMap[Garnish::OrangePeel]["tart"] = 1;
    garnishFlavorMap[Garnish::OrangePeel]["bitter"] = 3;

    garnishFlavorMap[Garnish::Cherry]["bitter"] = 1;
    garnishFlavorMap[Garnish::Cherry]["fruity"] = 2;
}
