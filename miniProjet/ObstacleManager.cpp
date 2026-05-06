#include "ObstacleManager.h"
#include "Constants.h"
#include <cstdlib>
#include <ctime>

// ─────────────────────────────────────────
//  Constructeur
// ─────────────────────────────────────────
ObstacleManager::ObstacleManager()
    : spawnTimer(1.5f),      // demarre presque plein -> 1er obstacle rapide
    spawnInterval(OBS_SPAWN_INTERVAL),
    currentSpeed(OBS_MIN_SPEED)
{
    std::srand((unsigned int)std::time(nullptr));
}

// ─────────────────────────────────────────
//  Destructeur
// ─────────────────────────────────────────
ObstacleManager::~ObstacleManager() {
    for (Obstacle* obs : obstacles)
        delete obs;
    obstacles.clear();
}

// ─────────────────────────────────────────
//  Mise a jour
// ─────────────────────────────────────────
void ObstacleManager::update(float deltaTime) {
    // Mise a jour de chaque obstacle
    for (Obstacle* obs : obstacles)
        obs->update();

    // Suppression des obstacles sortis
    removeOffScreen();

    // Chrono de spawn
    spawnTimer += deltaTime;
    if (spawnTimer >= spawnInterval) {
        spawnTimer = 0.f;
        spawnObstacle();
        increaseSpeed();
    }
}

// ─────────────────────────────────────────
//  Dessin
// ─────────────────────────────────────────
void ObstacleManager::draw(sf::RenderWindow& window) {
    for (Obstacle* obs : obstacles)
        obs->draw(window);
}

// ─────────────────────────────────────────
//  Spawn aleatoire
// ─────────────────────────────────────────
void ObstacleManager::spawnObstacle() {
    int choice = std::rand() % 4;
    ObstacleType type;

    switch (choice) {
    case 0:  type = ObstacleType::WOLF;  break;
    case 1:  type = ObstacleType::TRAP;  break;
    case 2:  type = ObstacleType::CROW;  break;
    default: type = ObstacleType::DRONE; break;
    }

    obstacles.push_back(new Obstacle(type, currentSpeed));
}

// ─────────────────────────────────────────
//  Suppression hors ecran
// ─────────────────────────────────────────
void ObstacleManager::removeOffScreen() {
    for (int i = (int)obstacles.size() - 1; i >= 0; i--) {
        if (obstacles[i]->isOffScreen()) {
            delete obstacles[i];
            obstacles.erase(obstacles.begin() + i);
        }
    }
}

// ─────────────────────────────────────────
//  Difficulte progressive
// ─────────────────────────────────────────
void ObstacleManager::increaseSpeed() {
    if (currentSpeed < OBS_MAX_SPEED)
        currentSpeed += 0.2f;

    if (spawnInterval > 1.0f)
        spawnInterval -= 0.04f;
}

// ─────────────────────────────────────────
//  Reset
// ─────────────────────────────────────────
void ObstacleManager::reset() {
    for (Obstacle* obs : obstacles)
        delete obs;
    obstacles.clear();

    spawnTimer = 1.5f;    // meme chose qu'au constructeur
    spawnInterval = OBS_SPAWN_INTERVAL;
    currentSpeed = OBS_MIN_SPEED;
}

// ─────────────────────────────────────────
//  Getter
// ─────────────────────────────────────────
std::vector<Obstacle*>& ObstacleManager::getObstacles() {
    return obstacles;
}