// Fireworks - Beginning C++ Game Programming, 4th Edition
// Chapter 9: a particle system. Thousands of sparks, each a Particle struct,
// stored in a std::vector, moved with a little vector math and gravity,
// faded out through their color's alpha, and drawn in one fast VertexArray.

#include "Particle.h"
#include <SFML/Graphics.hpp>
#include <vector>
#include <cstdlib>   // rand, srand
#include <ctime>     // time
#include <cmath>     // cos, sin
#include <cstdint>   // std::uint8_t
#include <optional>  // std::optional (SFML 3 events)

using namespace sf;

// Launch a burst of sparks from 'origin'.
//
// Note the "std::vector<Particle>& particles" parameter - the & makes it a
// REFERENCE, so we add sparks to the caller's own vector rather than to a
// throwaway copy. (References are the subject of the previous chapter.)
void launchFirework(std::vector<Particle>& particles, Vector2f origin)
{
	// Give the whole burst one bright random color. Each channel is 128-255,
	// so the color is always on the bright half - fireworks aren't muddy.
	Color burstColor(
		static_cast<std::uint8_t>(128 + rand() % 128),
		static_cast<std::uint8_t>(128 + rand() % 128),
		static_cast<std::uint8_t>(128 + rand() % 128));

	const int sparkCount = 600;
	for (int i = 0; i < sparkCount; i++)
	{
		// A random direction all the way around the circle (0-359 degrees),
		// converted to radians because that's what sin and cos expect.
		float angle = static_cast<float>(rand() % 360) * (3.14159265f / 180.f);

		// A random speed, so the sparks fill a disc rather than a thin ring.
		float speed = static_cast<float>(rand() % 400 + 100);

		Particle p;
		p.position = origin;

		// Turn an angle + a speed into a velocity vector with a little trig:
		// x uses cosine, y uses sine.
		p.velocity = { std::cos(angle) * speed, std::sin(angle) * speed };

		p.color = burstColor;
		p.totalLifetime = 1.5f + static_cast<float>(rand() % 100) / 100.f; // 1.5 - 2.49s
		p.lifetime = p.totalLifetime;

		particles.push_back(p);
	}
}

int main()
{
	RenderWindow window(VideoMode({ 1920u, 1080u }), "Fireworks", State::Fullscreen);

	// All the sparks currently alive, of any firework
	std::vector<Particle> particles;

	srand(static_cast<unsigned>(time(nullptr)));

	// Gravity, in pixels per second, per second - it pulls every spark down.
	const float GRAVITY = 200.f;

	Clock clock;

	float timeToNextFirework = 0.f;   // auto-launch timer
	bool mouseWasDown = false;        // for detecting a fresh click

	while (window.isOpen())
	{
		/*
		****************************************
		Handle input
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

		// Launch a firework wherever you click (once per click, not per frame)
		bool mouseDown = Mouse::isButtonPressed(Mouse::Button::Left);
		if (mouseDown && !mouseWasDown)
		{
			Vector2i m = Mouse::getPosition(window);
			launchFirework(particles, Vector2f(static_cast<float>(m.x), static_cast<float>(m.y)));
		}
		mouseWasDown = mouseDown;

		/*
		****************************************
		Update
		****************************************
		*/

		float dt = clock.restart().asSeconds();

		// Auto-launch a firework every so often, high in the sky
		timeToNextFirework -= dt;
		if (timeToNextFirework <= 0.f)
		{
			float x = static_cast<float>(rand() % 1920);
			float y = static_cast<float>(rand() % 400 + 100);   // upper part of the screen
			launchFirework(particles, { x, y });
			timeToNextFirework = 0.5f + static_cast<float>(rand() % 100) / 100.f;
		}

		// Move and age every spark
		for (Particle& p : particles)
		{
			p.velocity.y += GRAVITY * dt;    // gravity accelerates the spark downward
			p.position += p.velocity * dt;   // move by velocity, scaled by frame time
			p.lifetime -= dt;

			// Fade out: alpha runs from 255 (full life) down to 0 (dead)
			float fraction = p.lifetime / p.totalLifetime;
			if (fraction < 0.f)
			{
				fraction = 0.f;
			}
			p.color.a = static_cast<std::uint8_t>(255.f * fraction);
		}

		// Remove sparks whose life has run out. std::erase_if (C++20) does the
		// whole "find the dead ones and remove them" job in a single line.
		std::erase_if(particles, [](const Particle& p) { return p.lifetime <= 0.f; });

		/*
		****************************************
		Draw
		****************************************
		*/

		// One VertexArray of points = a single draw call for every spark alive,
		// however many thousands there are. This is why particle systems can be
		// so large: we don't draw each spark separately.
		VertexArray sparks(PrimitiveType::Points, particles.size());
		for (std::size_t i = 0; i < particles.size(); i++)
		{
			sparks[i].position = particles[i].position;
			sparks[i].color = particles[i].color;
		}

		window.clear();
		window.draw(sparks);
		window.display();
	}

	return 0;
}
