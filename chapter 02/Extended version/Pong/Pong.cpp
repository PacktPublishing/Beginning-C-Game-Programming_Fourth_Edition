// Pong - EXTENDED VERSION
// Beginning C++ Game Programming, 4th Edition
//
// This is the expanded Pong promised in Chapter 7. It is the finished
// Chapter 7 game plus:
//
//     * sound effects       - generated in code, so no new assets to download
//     * a rising difficulty - the ball speeds up with every return
//     * an angled bounce    - where you hit the bat decides where it goes
//
// A NOTE BEFORE YOU READ ON: the angled bounce is the answer to Chapter 7's
// AI Exercise. If you have not tried that one yet, go and do it first - you
// will get far more out of it than you will from reading my version.
//
// ASSETS: none needed beyond RobotoMono-Light.ttf, which you already have.
// Drop these files into your Pong project in place of the originals. Two of
// them are new, SoundFX.h and SoundFX.cpp, so Visual Studio does not know
// about them yet: right-click the project in Solution Explorer and choose
// Add > Existing Item to bring them in.

#include "Bat.h"
#include "Ball.h"
#include "SoundFX.h"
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

	// Every sound the game makes, built the moment this line runs
	SoundFX sound;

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

		// Has the ball hit the bottom? The player missed it.
		if (ballPos.position.y > static_cast<float>(window.getSize().y))
		{
			ball.reboundBottom();

			// Back to a gentle pace - whatever speed the last rally built up
			// to, the next one starts fresh
			ball.resetSpeed();
			sound.playLifeLost();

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
			sound.playScore();
		}

		// Has the ball hit the left or right edge?
		if (ballPos.position.x < 0.f ||
			ballPos.position.x + ballPos.size.x > static_cast<float>(window.getSize().x))
		{
			ball.reboundSides();
			sound.playWall();
		}

		// Has the ball hit the bat? (SFML 3: findIntersection returns an
		// optional that is "true" when the two rectangles overlap.)
		if (ball.getPosition().findIntersection(bat.getPosition()))
		{
			// Work out WHERE along the bat we were hit, as a fraction from
			// -1 (the far left end) through 0 (dead center) to +1 (far right).
			// Both rectangles know their own position and size, so this is
			// just the gap between the two centers, measured in half-bats.
			FloatRect batPos = bat.getPosition();
			float batCenterX = batPos.position.x + (batPos.size.x / 2.f);
			float ballCenterX = ballPos.position.x + (ballPos.size.x / 2.f);
			float hitOffset = (ballCenterX - batCenterX) / (batPos.size.x / 2.f);

			ball.reboundBat(hitOffset);
			sound.playBatHit();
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
