#ifndef ANIMAL_H
#define ANIMAL_H

#include <utility>
#include <vector>
#include "Entity.h"

class Animal : public Entity {
private:
    int hunger;
    int cyclesUntilMove;

    static int randomPeriod();

protected:
    static const int START_HUNGER = 10;
    static const int MOVE_COST = 2;
    static const int BIRTH_COST = 4;
    static const int FOOD_VALUE = 2;

    Animal();
    Animal(int x, int y);

    bool isTimeToMove();
    bool isHungry(int threshold) const;
    void feed();
    void spendHunger(int amount);

    static std::pair<int, int> randomCell(const std::vector<std::pair<int, int>>& cells);

public:
    double getHunger() const;
};

#endif
