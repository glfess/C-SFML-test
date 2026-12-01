#include "Game.h"
#include "GameObject.h"
#include "TestLevel.h"
#include <SFML/Graphics.hpp>
#include <iostream>
#include "Input.h"
#include <algorithm>

void Game::gameLoad() {
    sf::RenderWindow window(sf::VideoMode({ 1024u, 768u }), "2-d platform");
    window.setFramerateLimit(60);

    loadTexture();

    TestLevel testlevel(*this);
    Input input;

    window.clear(sf::Color::Black);
    testlevel.loadLevel();
    while (window.isOpen())
    {
        deltatime = std::min(clock.restart().asSeconds(), 0.05f);
        while (const std::optional event = window.pollEvent())
        {
            if (event->is<sf::Event::Closed>())
                window.close();
        }
        input.update();
        testlevel.update(deltatime, input);

        window.clear(sf::Color::Black);
        testlevel.draw(window);
        window.display();
    }
}
