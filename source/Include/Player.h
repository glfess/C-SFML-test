//Player.h
#pragma once
#include "Entity.h"
#include <SFML/Graphics.hpp>
#include "Game.h"
#include <algorithm>

class Player :
    public Entity
{

public:
    Player(sf::Vector2f position, const sf::Texture* texture)
        : Entity(position, texture)
    {
        setShape(new sf::RectangleShape());
        setSize({ 50.f, 50.f });
        setTexture(*texture);
        speed = 500.0f;
    }
    
    void update(float deltatime)
    {
        auto& physics = Physics::getInstance();

        velocity = physics.applyGravity(velocity, deltatime, gravity);
        velocity.y = std::min(velocity.y, 900.f);

        velocity = physics.MaxSpeed(velocity, maxspeed);

        movingX = false;
    }

    void draw(sf::RenderWindow& window) override
    {
        if (shape && getVisible())
        {
            window.draw(*shape);
        }
    }

    void HandleInput(const Input& input, float deltatime) {
        (void)deltatime;

        auto& physics = Physics::getInstance();
        maxspeed = input.ShiftKeyPressed() ? 500.f : 200.f;
        const int direction = static_cast<int>(input.DKeyPressed()) - static_cast<int>(input.AKeyPressed());
        velocity.x = direction * maxspeed;
        movingX = direction != 0;

        if (input.SpaceKeyPressed() && onGround == true)
        {
            velocity.y = physics.applyJump(jumpStrength);
            onGround = false;

        }
    }
private:
};

