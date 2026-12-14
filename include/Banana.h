#ifndef BANANA_H
#define BANANA_H

#include "Entity.h"

class Banana : public Entity {
private:
    int age;
    static const int MAX_AGE = 10;

public:
    Banana();
    Banana(int x, int y);

    void update(Ecosystem& eco) override;
    char getSymbol() const override;
    std::string getType() const override;
};

#endif // BANANA_H