#include "Monkey.h"
#include <cstdlib>
#include "Ecosystem.h"

int Monkey::population = 0;

Monkey::Monkey() : Animal() {
    ++population;
}

Monkey::Monkey(int x, int y) : Animal(x, y) {
    ++population;
}

Monkey::~Monkey() {
    --population;
}

void Monkey::update(Ecosystem& eco) {
    if (!isTimeToMove()) return;

    std::vector<std::pair<int, int>> cells;
    for (int ny = y - MOVE_RADIUS; ny <= y + MOVE_RADIUS; ++ny) {
        for (int nx = x - MOVE_RADIUS; nx <= x + MOVE_RADIUS; ++nx) {
            if (!eco.isValidCoord(nx, ny)) continue;
            Entity* target = eco.getEntityAt(nx, ny);
            if (target == nullptr || target->getType() == "Banana") {
                cells.push_back({ nx, ny });
            }
        }
    }
    if (cells.empty()) return;

    const int oldX = x;
    const int oldY = y;
    const std::pair<int, int> cell = randomCell(cells);

    Entity* banana = eco.getEntityAt(cell.first, cell.second);
    if (banana != nullptr) {
        banana->kill();
        feed();
    }
    setPosition(cell.first, cell.second);
    spendHunger(MOVE_COST);

    if (isAlive && std::rand() % 100 < BIRTH_CHANCE) {
        eco.addEntity(new Monkey(oldX, oldY));
        spendHunger(BIRTH_COST);
    }
}

char Monkey::getSymbol() const {
    return 'M';
}

std::string Monkey::getType() const {
    return "Monkey";
}

int Monkey::getPopulation() {
    return population;
}
