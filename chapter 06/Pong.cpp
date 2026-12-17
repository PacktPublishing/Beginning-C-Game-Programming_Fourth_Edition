// Pong - Beginning C++ Game Programming, 4th Edition
// End of Chapter 6: our first class (Bat), a HUD, and a movable bat.

#include "Bat.h"
#include <SFML/Graphics.hpp>
#include <format>    // for std::format (C++20)
#include <optional>  // for std::optional (SFML 3 events)

using namespace sf;

int main()
{
	// Create and open a window for the game
	RenderWindow window(VideoMode({ 1920u, 1080u }), "Pong", State::Fullscreen);

	int score = 0;
	int lives = 3;

	// Create a bat, centered near the bottom of the screen
	Bat bat(1920.f / 2.f - 100.f, 1080.f - 50.f);

	// The HUD - a font, then a Text (which needs the font at construction)
	Font font("RobotoMono-Light.ttf");
	Text hud(font, "Score: 0    Lives: 3", 75);
	hud.setFillColor(Color::White);
	hud.setPosition({ 20.f, 20.f });

	// A clock for timing
	Clock clock;

	while (window.isOpen())
	{
		/*
		****************************************
		Handle the player's input
		****************************************
		*/

		while (const std::optional event = window.pollEvent())
		{
			if (event->is<Event::Closed>())
			{
				window.close();
			}
		}

		// Quit
		if (Keyboard::isKeyPressed(Keyboard::Key::Escape))
		{
			window.close();
		}

		// Move the bat left or right - or stop it when no key is held
		if (Keyboard::isKeyPressed(Keyboard::Key::Left))
		{
			bat.moveLeft();
		}
		else
		{
			bat.stopLeft();
		}

		if (Keyboard::isKeyPressed(Keyboard::Key::Right))
		{
			bat.moveRight();
		}
		else
		{
			bat.stopRight();
		}

		/*
		****************************************
		Update the bat and the HUD
		****************************************
		*/

		Time dt = clock.restart();
		bat.update(dt);

		hud.setString(std::format("Score: {}    Lives: {}", score, lives));

		/*
		****************************************
		Draw the bat and the HUD
		****************************************
		*/

		window.clear();
		window.draw(hud);
		window.draw(bat.getShape());
		window.display();
	}

	return 0;
}
