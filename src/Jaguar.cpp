#include "Jaguar.h"
#include "Ecosystem.h"

int Jaguar::population = 0;

Jaguar::Jaguar() : Animal() {
    ++population;
}

Jaguar::Jaguar(int x, int y) : Animal(x, y) {
    ++population;
}

Jaguar::~Jaguar() {
    --population;
}

void Jaguar::update(Ecosystem& eco) {
    if (isHungry(HUNT_THRESHOLD) && hunt(eco)) return;
    if (isTimeToMove()) {
        wander(eco);
    }
}

bool Jaguar::hunt(Ecosystem& eco) {
    std::vector<Entity*> monkeys = eco.getEntitiesInRadius(x, y, HUNT_RADIUS, "Monkey");
    if (monkeys.empty()) return false;

    std::vector<std::pair<int, int>> cells;
    for (Entity* monkey : monkeys) {
        cells.push_back({ monkey->getX(), monkey->getY() });
    }
    const std::pair<int, int> cell = randomCell(cells);

    eco.getEntityAt(cell.first, cell.second)->kill();
    setPosition(cell.first, cell.second);
    feed();
    return true;
}

void Jaguar::wander(Ecosystem& eco) {
    std::vector<std::pair<int, int>> cells;
    for (int ny = y - 1; ny <= y + 1; ++ny) {
        for (int nx = x - 1; nx <= x + 1; ++nx) {
            if (eco.isCellEmpty(nx, ny)) {
                cells.push_back({ nx, ny });
            }
        }
    }
    if (cells.empty()) return;

    const std::pair<int, int> cell = randomCell(cells);
    setPosition(cell.first, cell.second);
    spendHunger(MOVE_COST);
}

char Jaguar::getSymbol() const {
    return 'J';
}

std::string Jaguar::getType() const {
    return "Jaguar";
}

int Jaguar::getPopulation() {
    return population;
}
