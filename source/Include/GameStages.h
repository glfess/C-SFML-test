#pragma once
#include <SFML/Graphics.hpp>
#include "Input.h"

class GameStages
{
public:
	virtual ~GameStages() = default;
	virtual void loadLevel() = 0;

	virtual void update(float deltatime, const Input& input) = 0;
protected:
};

