#ifndef DRINK_H
#define DRINK_H

#include "ingredients.h"
#include <map>
#include <string>

class Drink {
public:
    std::map<Spirit, double> spirits;
    std::map<Mixer, double> mixers;
    std::map<Sweetener, double> sweeteners;
    std::map<Garnish, bool> garnishes;

    std::map<std::string, double> flavorProfile;

    Drink();
    void addSpirit(Spirit spirit, int quantity);
    void addMixer(Mixer mixer, int quantity);
    void addSweetener(Sweetener sweetener, int quantity);
    void addGarnish(Garnish garnish, bool isAdded);
};

#endif // DRINK_H
