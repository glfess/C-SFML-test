#pragma once
#include <SFML/Graphics.hpp>
#include <stdexcept>

class Game {
public:
    void gameLoad();
    void loadTexture() {
        if (!playerTexture.loadFromFile("resources/playerSprite.png"))
            throw std::runtime_error("Failed to load playerSprite.png");
        if (!groundTexture.loadFromFile("resources/groundSprite.png"))
            throw std::runtime_error("Failed to load groundSprite.png");
        if (!obstacleTexture.loadFromFile("resources/boxSprite.png"))
            throw std::runtime_error("Failed to load boxSprite.png");
    }

    const sf::Texture& getPlayerSprite() const { return playerTexture; }
    const sf::Texture& getGroundSprite() const { return groundTexture; }
    const sf::Texture& getObstacleSprite() const { return obstacleTexture; }

private:
    sf::Texture playerTexture;
    sf::Texture groundTexture;
    sf::Texture obstacleTexture;
    sf::Clock clock;
    float deltatime = 0.f;
};
