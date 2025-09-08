#include "Physics.h"
#include <vector>
#include "Entity.h"
#include "GameObject.h"

bool Physics::computeCollision(const sf::FloatRect& a, const sf::FloatRect& b,
    const sf::Vector2f& velocity, sf::Vector2f& correction)
{
    if (!a.findIntersection(b))
        return false;

    float dx1 = (b.position.x + b.size.x) - a.position.x;
    float dx2 = (a.position.x + a.size.x) - b.position.x;
    float dy1 = (b.position.y + b.size.y) - a.position.y;
    float dy2 = (a.position.y + a.size.y) - b.position.y;

    float minX = std::min(dx1, dx2);
    float minY = std::min(dy1, dy2);

    correction = { 0.f, 0.f };

    if (minX < minY) {
        // коллизия по X
        if (velocity.x > 0)       correction.x = -minX;
        else if (velocity.x < 0) correction.x = minX;
    }
    else {
        // коллизия по Y
        if (velocity.y > 0)       correction.y = -minY ;
        else if (velocity.y < 0) correction.y = minY;
    }

    return true;
}

