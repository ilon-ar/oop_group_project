#ifndef ENTITY_H
#define ENTITY_H

#include <string>

class Ecosystem; 

class Entity {
protected:
    int x;
    int y;
    bool isAlive;

public:
    Entity();
    Entity(int x, int y);

    virtual ~Entity() = default;

    int getX() const;
    int getY() const;
    bool getIsAlive() const;

    void setPosition(int newX, int newY);
    void kill();

    virtual void update(Ecosystem& eco) = 0;
    virtual char getSymbol() const = 0;
    virtual std::string getType() const = 0;
};

#endif // ENTITY_H
