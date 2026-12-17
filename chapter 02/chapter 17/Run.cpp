// Run! - Beginning C++ Game Programming, 4th Edition
// End of Chapter 17: a playable skeleton. A player built by the Factory falls under
// gravity, lands on a platform, and jumps when you press Space - with input routed
// through an InputDispatcher instead of a pile of if-statements. The whole world is
// a list of GameObjects, each a bundle of components.

#include <SFML/Graphics.hpp>
#include <memory>
#include <vector>
#include <optional>
#include "GameObject.h"
#include "Factory.h"
#include "InputDispatcher.h"

using namespace sf;

int main()
{
	RenderWindow window(VideoMode({ 1280u, 720u }), "Run!");
	window.setFramerateLimit(60);

	constexpr float JUMP_SPEED = -900.f;   // negative is up

	// The Factory builds our objects; we just say what we want and where.
	auto player = makePlayer({ 575.f, 80.f });

	std::vector<std::unique_ptr<GameObject>> platforms;
	platforms.push_back(makePlatform({ 0.f, 640.f }, { 1280.f, 80.f }));   // the ground
	platforms.push_back(makePlatform({ 480.f, 460.f }, { 260.f, 40.f }));  // a ledge

	bool playerOnGround = false;

	// Wire input once, declaratively: "Space means jump." The dispatcher stores this
	// lambda and calls it whenever Space is pressed. The lambda captures the world it
	// needs by reference, so it can act on the real player and grounded flag.
	InputDispatcher input;
	input.bind(Keyboard::Key::Space, [&]()
	{
		if (playerOnGround)
		{
			player->velocity.y = JUMP_SPEED;
			playerOnGround = false;
		}
	});

	Clock clock;
	while (window.isOpen())
	{
		// --- Input ---
		while (const std::optional event = window.pollEvent())
		{
			if (event->is<Event::Closed>())
			{
				window.close();
			}
			if (const auto* key = event->getIf<Event::KeyPressed>())
			{
				input.dispatch(key->code);   // let the dispatcher decide what to do
			}
		}
		if (Keyboard::isKeyPressed(Keyboard::Key::Escape))
		{
			window.close();
		}

		// --- Update ---
		float dt = clock.restart().asSeconds();
		if (dt > 0.1f) { dt = 0.1f; }   // clamp a stutter so we can't tunnel through a platform

		player->update(dt);
		for (auto& p : platforms) { p->update(dt); }

		// Landing: if the player is moving down and overlapping a platform, sit them
		// on top of it. A deliberately simple resolution - enough for a runner.
		playerOnGround = false;
		for (auto& p : platforms)
		{
			if (player->velocity.y >= 0.f &&
				player->getBounds().findIntersection(p->getBounds()))
			{
				player->position.y = p->position.y - player->size.y;
				player->velocity.y = 0.f;
				playerOnGround = true;
			}
		}

		// --- Draw ---
		window.clear(Color(30, 30, 46));
		for (auto& p : platforms) { p->draw(window); }
		player->draw(window);
		window.display();
	}

	return 0;
}
