#include "Banana.h"
#include "Ecosystem.h"

Banana::Banana() : Entity(), age(0) {}

Banana::Banana(int x, int y) : Entity(x, y), age(0) {}

void Banana::update(Ecosystem& eco) {
    (void)eco; // параметр не используется, но нужен по сигнатуре
    age++;
    if (age >= MAX_AGE) {
        kill();
    }
}

char Banana::getSymbol() const {
    return 'B';
}

std::string Banana::getType() const {
    return "Banana";
}