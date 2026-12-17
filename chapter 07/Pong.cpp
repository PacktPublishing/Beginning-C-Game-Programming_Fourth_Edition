// Pong - Beginning C++ Game Programming, 4th Edition
// End of Chapter 7: the finished game - a bouncing ball, AABB collision,
// scoring, and lives.

#include "Bat.h"
#include "Ball.h"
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

	// Create a ball at the top center
	Ball ball(1920.f / 2.f, 0.f);

	// The HUD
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

		if (Keyboard::isKeyPressed(Keyboard::Key::Escape))
		{
			window.close();
		}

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
		Update the bat, the ball and the HUD
		****************************************
		*/

		Time dt = clock.restart();
		bat.update(dt);
		ball.update(dt);

		hud.setString(std::format("Score: {}    Lives: {}", score, lives));

		// Take a snapshot of the ball's rectangle for the collision checks
		FloatRect ballPos = ball.getPosition();

		// Has the ball hit the bat? (SFML 3: findIntersection returns an
        // optional that is "true" when the two rectangles overlap.)
		if (ballPos.findIntersection(bat.getPosition()))
		{
			ball.reboundBatOrTop();
		}
		
		// Has the ball hit the bottom? The player missed it.
		if (ballPos.position.y > static_cast<float>(window.getSize().y))
		{
			ball.reboundBottom();

			lives--;
			if (lives < 1)
			{
				// Out of lives - start over
				score = 0;
				lives = 3;
			}
		}

		// Has the ball hit the top? Score a point and send it back down.
		if (ballPos.position.y < 0.f)
		{
			ball.reboundBatOrTop();
			score++;
		}

		// Has the ball hit the left or right edge?
		if (ballPos.position.x < 0.f ||
			ballPos.position.x + ballPos.size.x > static_cast<float>(window.getSize().x))
		{
			ball.reboundSides();
		}

		/*
		****************************************
		Draw the bat, the ball and the HUD
		****************************************
		*/

		window.clear();
		window.draw(hud);
		window.draw(bat.getShape());
		window.draw(ball.getShape());
		window.display();
	}

	return 0;
}
