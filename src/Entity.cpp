#include "Entity.h"

Entity::Entity() : x(0), y(0), isAlive(true) {}

Entity::Entity(int x, int y) : x(x), y(y), isAlive(true) {}

int Entity::getX() const {
    return x;
}

int Entity::getY() const {
    return y;
}

bool Entity::getIsAlive() const {
    return isAlive;
}

void Entity::setPosition(int newX, int newY) {
    x = newX;
    y = newY;
}

void Entity::kill() {
    isAlive = false;
}
