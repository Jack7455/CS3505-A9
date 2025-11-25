#ifndef CUSTOMER_H
#define CUSTOMER_H

#include "drink.h"
#include <map>
#include <string>

class Customer {
public:
    std::string name;
    std::map<std::string, int> characteristics;
    Drink *perferredDrink;

    Customer(Drink *drink);
    Customer(int tart, int sweet, int bitter, int fruity, int strong);
    void updateCharacteristics();
};

#endif // CUSTOMER_H
