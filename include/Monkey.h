#ifndef MONKEY_H
#define MONKEY_H

#include "Animal.h"

class Monkey : public Animal {
private:
    static const int MOVE_RADIUS = 3;
    static const int BIRTH_CHANCE = 25;
    static int population;

public:
    Monkey();
    Monkey(int x, int y);
    Monkey(const Monkey&) = delete;
    Monkey& operator=(const Monkey&) = delete;
    ~Monkey() override;

    void update(Ecosystem& eco) override;
    char getSymbol() const override;
    std::string getType() const override;

    static int getPopulation();
};

#endif