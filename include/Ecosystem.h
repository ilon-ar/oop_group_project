#ifndef ECOSYSTEM_H
#define ECOSYSTEM_H

#include <vector>
#include <string>
#include "Entity.h"

class Ecosystem {
private:
    static const int WIDTH = 10;
    static const int HEIGHT = 10;

    std::vector<Entity*> entities;
    std::vector<Entity*> pendingEntities; 
    int cycleCount;

    void cleanupDeadEntities();
    void mergePendingEntities();
    void spawnBananaRandomly();
    void maintainJaguarPopulation();

public:
    Ecosystem();
    ~Ecosystem();

    Ecosystem(const Ecosystem&) = delete;
    Ecosystem& operator=(const Ecosystem&) = delete;

    void initWorld(int initialBananas = 8, int initialMonkeys = 5, int initialJaguars = 2);
    void step(); 
    void render() const; 

    bool isValidCoord(int x, int y) const;
    bool isCellEmpty(int x, int y) const;
    Entity* getEntityAt(int x, int y) const;
    std::vector<Entity*> getEntitiesInRadius(int centerX, int centerY, int radius, const std::string& targetType) const;
    void addEntity(Entity* entity);

    int getWidth() const;
    int getHeight() const;
    int getCycleCount() const;
    int countByType(const std::string& type) const;
};

#endif // ECOSYSTEM_H
