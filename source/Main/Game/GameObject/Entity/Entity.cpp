#include "Entity.h"

void Entity::resolveCollision(const std::vector<GameObject*>& objects, float dt)
{
    onGround = false;

    const auto moveAxis = [&](bool horizontal) {
        const float delta = (horizontal ? velocity.x : velocity.y) * dt;
        if (delta == 0.f) return;
        if (horizontal) pos.x += delta;
        else pos.y += delta;
        shape->setPosition(pos);

        for (const GameObject* other : objects) {
            if (!other->getCollidable() || !other->getEnable()) continue;
            const auto intersection = getBounds().findIntersection(other->getBounds());
            if (!intersection) continue;

            if (horizontal) {
                pos.x += delta >= 0.f ? -intersection->size.x : intersection->size.x;
                velocity.x = 0.f;
            } else {
                pos.y += delta >= 0.f ? -intersection->size.y : intersection->size.y;
                if (delta >= 0.f) onGround = true;
                velocity.y = 0.f;
            }
            shape->setPosition(pos);
        }
    };

    moveAxis(true);
    moveAxis(false);
}
