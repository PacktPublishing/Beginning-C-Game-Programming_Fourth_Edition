// Factory.cpp - the recipes.
#include "Factory.h"
#include "GameObject.h"
#include "RectangleGraphics.h"
#include "PhysicsComponent.h"

std::unique_ptr<GameObject> makePlayer(sf::Vector2f position)
{
	auto player = std::make_unique<GameObject>();
	player->tag = "player";
	player->position = position;
	player->size = { 50.f, 80.f };

	// A player falls (physics) and is drawn as a green box (graphics).
	player->addComponent(std::make_unique<PhysicsComponent>());
	player->addComponent(std::make_unique<RectangleGraphics>(sf::Color(100, 220, 120)));

	return player;
}

std::unique_ptr<GameObject> makePlatform(sf::Vector2f position, sf::Vector2f size)
{
	auto platform = std::make_unique<GameObject>();
	platform->tag = "platform";
	platform->position = position;
	platform->size = size;

	// A platform just sits there and is drawn - no physics, so it never falls.
	platform->addComponent(std::make_unique<RectangleGraphics>(sf::Color(90, 90, 120)));

	return platform;
}
