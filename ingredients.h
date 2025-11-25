#ifndef INGREDIENTS_H
#define INGREDIENTS_H

#include <QString>
#include <QMap>

enum class Spirit {
    Vodka,
    Whiskey,
    Gin,
    Tequila
};

enum class Mixer {
    ClubSoda,
    Sprite,
    Coke,
    GingerBeer,
    CranberryJuice,
    OrangeJuice,
    GrapefruitJuice,
    PineappleJuice
};

enum class Sweetener {
    Grenadine,
    Amaretto,
    Jagermeister,
    CitrusBitters,
    Coffee,
    Maraschino
};

enum class Garnish {
    Lemon,
    Lime,
    OrangePeel,
    Cherry
};

extern QMap<Spirit, QString> SpiritImages;
extern QMap<Spirit, QString> SpiritNames;

#endif // INGREDIENTS_H
