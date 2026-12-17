// Factory.h - functions that assemble ready-made game objects from components.
#pragma once
#include <memory>
#include <SFML/System.hpp>

class GameObject;

// The Factory pattern: one place that knows the "recipe" for each kind of object.
// main() just asks for a player or a platform and gets a fully-built one back,
// without having to remember which components to bolt on. Change the recipe here,
// and every player in the game changes at once.
std::unique_ptr<GameObject> makePlayer(sf::Vector2f position);
std::unique_ptr<GameObject> makePlatform(sf::Vector2f position, sf::Vector2f size);
