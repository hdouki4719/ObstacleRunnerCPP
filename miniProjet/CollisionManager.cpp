#include "CollisionManager.h"

// ─────────────────────────────────────────
//  Gestion des collisions
// ─────────────────────────────────────────
void CollisionManager::handleCollisions(Player& player,
    ObstacleManager& obsManager)
{
    if (!player.getIsAlive()) return;

    sf::FloatRect playerHitbox = player.getHitbox();

    for (Obstacle* obs : obsManager.getObstacles()) {
        if (!obs->isActive()) continue;

        sf::FloatRect obsHitbox = obs->getHitbox();

        if (rectsOverlap(playerHitbox, obsHitbox)) {
            player.takeDamage();
            // On sort apres le premier choc de la frame
            // pour ne pas perdre 2 vies en une frame
            return;
        }
    }
}

// ─────────────────────────────────────────
//  Detection d'intersection entre 2 rectangles
// ─────────────────────────────────────────
bool CollisionManager::rectsOverlap(const sf::FloatRect& a,
    const sf::FloatRect& b)
{
    return a.left < b.left + b.width &&
        a.left + a.width  > b.left &&
        a.top  < b.top + b.height &&
        a.top + a.height > b.top;
}