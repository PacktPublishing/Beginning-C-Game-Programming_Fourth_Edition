// Factory.h - functions that assemble ready-made game objects from components.
#pragma once
#include <memory>
#include <SFML/System.hpp>

class GameObject;
class TextureAtlas;

// The Factory pattern: one place that knows the "recipe" for each kind of object.
// Both recipes now pull their art from the atlas by name, so no pixel coordinates
// leak into the game logic.
std::unique_ptr<GameObject> makePlayer(sf::Vector2f position, const TextureAtlas& atlas);
std::unique_ptr<GameObject> makePlatform(sf::Vector2f position, sf::Vector2f size,
	const TextureAtlas& atlas);
std::unique_ptr<GameObject> makeFireball(sf::Vector2f position, const TextureAtlas& atlas);
