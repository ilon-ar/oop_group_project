#ifndef JAGUAR_H
#define JAGUAR_H

#include "Animal.h"

class Jaguar : public Animal {
private:
    static const int HUNT_THRESHOLD = 4;
    static const int HUNT_RADIUS = 2;
    static int population;

    bool hunt(Ecosystem& eco);
    void wander(Ecosystem& eco);

public:
    Jaguar();
    Jaguar(int x, int y);
    Jaguar(const Jaguar&) = delete;
    Jaguar& operator=(const Jaguar&) = delete;
    ~Jaguar() override;

    void update(Ecosystem& eco) override;
    char getSymbol() const override;
    std::string getType() const override;

    static int getPopulation();
};

#endif
