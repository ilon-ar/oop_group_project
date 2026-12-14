#include "Ecosystem.h"
#include <iostream>
#include <cstdlib>
#include <cmath>
#include <algorithm>

// Подключи заголовки тиммейтов и сними комментарии с new Banana/Monkey/Jaguar,
// когда Ростик и Соня зальют свои классы в ветку:
// #include "Banana.h"
// #include "Monkey.h"
// #include "Jaguar.h"

Ecosystem::Ecosystem() : cycleCount(0) {}

Ecosystem::~Ecosystem() {
    for (Entity* e : entities) {
        delete e;
    }
    entities.clear();

    for (Entity* e : pendingEntities) {
        delete e;
    }
    pendingEntities.clear();
}

bool Ecosystem::isValidCoord(int x, int y) const {
    return x >= 0 && x < WIDTH && y >= 0 && y < HEIGHT;
}

bool Ecosystem::isCellEmpty(int x, int y) const {
    if (!isValidCoord(x, y)) return false;
    return getEntityAt(x, y) == nullptr;
}

Entity* Ecosystem::getEntityAt(int x, int y) const {
    for (Entity* e : entities) {
        if (e->getIsAlive() && e->getX() == x && e->getY() == y) {
            return e;
        }
    }
    for (Entity* e : pendingEntities) {
        if (e->getIsAlive() && e->getX() == x && e->getY() == y) {
            return e;
        }
    }
    return nullptr;
}

std::vector<Entity*> Ecosystem::getEntitiesInRadius(int centerX, int centerY, int radius, const std::string& targetType) const {
    std::vector<Entity*> result;
    for (Entity* e : entities) {
        if (!e->getIsAlive()) continue;
        if (e->getType() != targetType) continue;

        int dx = std::abs(e->getX() - centerX);
        int dy = std::abs(e->getY() - centerY);

        if ((dx != 0 || dy != 0) && !(std::max(dx, dy) > radius)) {
            result.push_back(e);
        }
    }
    return result;
}

void Ecosystem::addEntity(Entity* entity) {
    if (entity != nullptr) {
        pendingEntities.push_back(entity);
    }
}

void Ecosystem::cleanupDeadEntities() {
    for (auto it = entities.begin(); it != entities.end(); ) {
        if (!(*it)->getIsAlive()) {
            delete *it;
            it = entities.erase(it);
        } else {
            ++it;
        }
    }
}

void Ecosystem::mergePendingEntities() {
    for (Entity* e : pendingEntities) {
        entities.push_back(e);
    }
    pendingEntities.clear();
}

void Ecosystem::spawnBananaRandomly() {
    std::vector<std::pair<int, int>> emptyCells;
    for (int y = 0; y < HEIGHT; ++y) {
        for (int x = 0; x < WIDTH; ++x) {
            if (isCellEmpty(x, y)) {
                emptyCells.push_back({x, y});
            }
        }
    }

    if (!emptyCells.empty()) {
        int idx = std::rand() % emptyCells.size();
        int spawnX = emptyCells[idx].first;
        int spawnY = emptyCells[idx].second;
        (void)spawnX;
        (void)spawnY;
        // Раскомментировать после добавления класса Banana:
        // entities.push_back(new Banana(spawnX, spawnY));
    }
}

void Ecosystem::maintainJaguarPopulation() {
    int currentJaguars = countByType("Jaguar");
    const int MAX_JAGUARS = 2;

    if (!(currentJaguars < MAX_JAGUARS)) return;

    std::vector<std::pair<int, int>> borderCells;
    for (int y = 0; y < HEIGHT; ++y) {
        for (int x = 0; x < WIDTH; ++x) {
            bool isBorder = (x == 0 || x == WIDTH - 1 || y == 0 || y == HEIGHT - 1);
            if (isBorder && isCellEmpty(x, y)) {
                borderCells.push_back({x, y});
            }
        }
    }

    while (currentJaguars < MAX_JAGUARS && !borderCells.empty()) {
        int idx = std::rand() % borderCells.size();
        int spawnX = borderCells[idx].first;
        int spawnY = borderCells[idx].second;
        borderCells.erase(borderCells.begin() + idx);
        (void)spawnX;
        (void)spawnY;

        // Раскомментировать после добавления класса Jaguar:
        // entities.push_back(new Jaguar(spawnX, spawnY));
        currentJaguars++;
    }
}

void Ecosystem::initWorld(int initialBananas, int initialMonkeys, int initialJaguars) {
    for (Entity* e : entities) delete e;
    entities.clear();
    cycleCount = 0;

    int jaguarsToSpawn = std::min(initialJaguars, 2);
    for (int i = 0; i < jaguarsToSpawn; ++i) {
        int x = std::rand() % WIDTH;
        int y = std::rand() % HEIGHT;
        if (isCellEmpty(x, y)) {
            (void)x;
            (void)y;
            // entities.push_back(new Jaguar(x, y));
        }
    }

    int spawnedMonkeys = 0;
    int attempts = 0;
    while (spawnedMonkeys < initialMonkeys && attempts < 100) {
        int x = std::rand() % WIDTH;
        int y = std::rand() % HEIGHT;
        if (isCellEmpty(x, y)) {
            (void)x;
            (void)y;
            // entities.push_back(new Monkey(x, y));
            spawnedMonkeys++;
        }
        attempts++;
    }

    for (int i = 0; i < initialBananas; ++i) {
        spawnBananaRandomly();
    }
}

void Ecosystem::step() {
    cycleCount++;

    for (Entity* e : entities) {
        if (e->getIsAlive()) {
            e->update(*this);
        }
    }

    cleanupDeadEntities();
    mergePendingEntities();

    if (cycleCount % 2 == 0) {
        spawnBananaRandomly();
    }

    maintainJaguarPopulation();
}

void Ecosystem::render() const {
    char grid[HEIGHT][WIDTH];
    for (int y = 0; y < HEIGHT; ++y) {
        for (int x = 0; x < WIDTH; ++x) {
            grid[y][x] = '.';
        }
    }

    for (Entity* e : entities) {
        if (e->getIsAlive() && isValidCoord(e->getX(), e->getY())) {
            grid[e->getY()][e->getX()] = e->getSymbol();
        }
    }

    std::cout << "\n=== Цикл: " << cycleCount << " ===\n";
    std::cout << "+--------------------+\n";
    for (int y = 0; y < HEIGHT; ++y) {
        std::cout << "|";
        for (int x = 0; x < WIDTH; ++x) {
            std::cout << grid[y][x] << " ";
        }
        std::cout << "|\n";
    }
    std::cout << "+--------------------+\n";
    std::cout << "Бананы (B): " << countByType("Banana")
              << " | Обезьяны (M): " << countByType("Monkey")
              << " | Ягуары (J): " << countByType("Jaguar") << "\n";
}

int Ecosystem::getWidth() const {
    return WIDTH;
}

int Ecosystem::getHeight() const {
    return HEIGHT;
}

int Ecosystem::getCycleCount() const {
    return cycleCount;
}

int Ecosystem::countByType(const std::string& type) const {
    int count = 0;
    for (Entity* e : entities) {
        if (e->getIsAlive() && e->getType() == type) {
            count++;
        }
    }
    return count;
}
