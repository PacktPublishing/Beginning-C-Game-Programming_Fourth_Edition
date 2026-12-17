// Factory.cpp - the recipes.
#include "Factory.h"
#include "GameObject.h"
#include "PhysicsComponent.h"
#include "SpriteGraphics.h"
#include "Animator.h"
#include "TextureAtlas.h"

std::unique_ptr<GameObject> makePlayer(sf::Vector2f position, const TextureAtlas& atlas)
{
	auto player = std::make_unique<GameObject>();
	player->tag = "player";
	player->position = position;
	player->size = { 64.f, 80.f };

	// The run strip is one named region; the Animator slices it into 6 frames. The
	// Animator is added BEFORE the SpriteGraphics so it sets the frame rectangle
	// first, and the graphics then scales that frame - not the whole strip.
	sf::IntRect runStrip = atlas.region("player_run");
	player->addComponent(std::make_unique<PhysicsComponent>());
	player->addComponent(std::make_unique<Animator>(runStrip, 6, 12.f));
	player->addComponent(std::make_unique<SpriteGraphics>(atlas.texture(), runStrip));

	return player;
}

std::unique_ptr<GameObject> makePlatform(sf::Vector2f position, sf::Vector2f size,
	const TextureAtlas& atlas)
{
	auto platform = std::make_unique<GameObject>();
	platform->tag = "platform";
	platform->position = position;
	platform->size = size;

	// One small tile from the atlas, stretched across the whole platform.
	platform->addComponent(std::make_unique<SpriteGraphics>(
		atlas.texture(), atlas.region("platform")));

	return platform;
}

std::unique_ptr<GameObject> makeFireball(sf::Vector2f position, const TextureAtlas& atlas)
{
	auto fireball = std::make_unique<GameObject>();
	fireball->tag = "fireball";
	fireball->position = position;
	fireball->size = { 50.f, 50.f };

	// Its flames are a 3-frame animation; caller sets its velocity to fly it in.
	sf::IntRect strip = atlas.region("fireball");
	fireball->addComponent(std::make_unique<Animator>(strip, 3, 6.f));
	fireball->addComponent(std::make_unique<SpriteGraphics>(atlas.texture(), strip));

	return fireball;
}
