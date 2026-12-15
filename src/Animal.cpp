#include "Animal.h"
#include <cstdlib>

Animal::Animal() : Entity(), hunger(START_HUNGER), cyclesUntilMove(randomPeriod()) {}

Animal::Animal(int x, int y) : Entity(x, y), hunger(START_HUNGER), cyclesUntilMove(randomPeriod()) {}

int Animal::randomPeriod() {
    return 1 + std::rand() % 3;
}

bool Animal::isTimeToMove() {
    if (--cyclesUntilMove > 0) return false;
    cyclesUntilMove = randomPeriod();
    return true;
}

bool Animal::isHungry(int threshold) const {
    return hunger <= threshold;
}

void Animal::feed() {
    hunger += FOOD_VALUE;
}

void Animal::spendHunger(int amount) {
    hunger -= amount;
    if (hunger <= 0) {
        kill();
    }
}

std::pair<int, int> Animal::randomCell(const std::vector<std::pair<int, int>>& cells) {
    return cells[std::rand() % cells.size()];
}

double Animal::getHunger() const {
    return hunger / 10.0;
}
