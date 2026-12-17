// Run! - Beginning C++ Game Programming, 4th Edition
// End of Chapter 18: the world comes to life. The player runs (a real animated
// sprite pulled from a texture atlas), a camera follows along, and a night-city
// skyline scrolls past with a parallax drift. Same engine as before - we've only
// bolted on new components, an atlas, and a moving View.

#include <SFML/Graphics.hpp>
#include <memory>
#include <vector>
#include <optional>
#include "GameObject.h"
#include "Factory.h"
#include "InputDispatcher.h"
#include "TextureAtlas.h"

using namespace sf;

int main()
{
	RenderWindow window(VideoMode({ 1280u, 720u }), "Run!");
	window.setFramerateLimit(60);

	constexpr float JUMP_SPEED = -900.f;
	constexpr float RUN_SPEED = 340.f;

	View mainView(FloatRect({ 0.f, 0.f }, { 1280.f, 720.f }));

	// One atlas holds the sprite sheet and its named regions, read from a data file.
	TextureAtlas atlas;
	atlas.load("graphics/texture.png", "graphics/atlas.txt");

	Texture backgroundTex("graphics/backgroundTexture.png");
	backgroundTex.setRepeated(true);
	Sprite background(backgroundTex);
	const float bgScale = 720.f / 441.f;
	background.setScale({ bgScale, bgScale });

	auto player = makePlayer({ 200.f, 0.f }, atlas);
	player->velocity.x = RUN_SPEED;                  // off she runs, to the right

	std::vector<std::unique_ptr<GameObject>> platforms;
	platforms.push_back(makePlatform({ -200.f, 560.f }, { 6000.f, 160.f }, atlas));  // ground
	platforms.push_back(makePlatform({ 700.f, 430.f }, { 220.f, 40.f }, atlas));
	platforms.push_back(makePlatform({ 1200.f, 350.f }, { 220.f, 40.f }, atlas));
	platforms.push_back(makePlatform({ 1750.f, 430.f }, { 220.f, 40.f }, atlas));

	bool playerOnGround = false;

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
		while (const std::optional event = window.pollEvent())
		{
			if (event->is<Event::Closed>())
			{
				window.close();
			}
			if (const auto* key = event->getIf<Event::KeyPressed>())
			{
				input.dispatch(key->code);
			}
		}
		if (Keyboard::isKeyPressed(Keyboard::Key::Escape))
		{
			window.close();
		}

		float dt = clock.restart().asSeconds();
		if (dt > 0.1f) { dt = 0.1f; }

		player->update(dt);
		for (auto& p : platforms) { p->update(dt); }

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

		mainView.setCenter({ player->position.x + 200.f, 360.f });

		float scroll = player->position.x * 0.3f;
		int rectW = static_cast<int>(1280.f / bgScale) + 2;
		background.setTextureRect(IntRect({ static_cast<int>(scroll), 0 }, { rectW, 441 }));

		window.clear(Color(20, 20, 30));
		window.setView(window.getDefaultView());
		window.draw(background);
		window.setView(mainView);
		for (auto& p : platforms) { p->draw(window); }
		player->draw(window);
		window.display();
	}

	return 0;
}
