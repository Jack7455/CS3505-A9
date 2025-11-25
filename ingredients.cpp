#include "ingredients.h"

QMap<Spirit, QString> SpiritImages = {
    { Spirit::Vodka, ":/bottles/kamchatkaVodka" },
    { Spirit::Whiskey, ":/bottles/jackDaniels" },
    { Spirit::Gin, ":/bottles/1800Tequila" },
    { Spirit::Tequila, ":/bottles/bombaySapphire" }
};

QMap<Spirit, QString> SpiritNames = {
    { Spirit::Vodka, "Vodka" },
    { Spirit::Whiskey, "Whiskey" },
    { Spirit::Gin, "Gin" },
    { Spirit::Tequila, "Tequila" }
};
