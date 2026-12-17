// Run! - Beginning C++ Game Programming, 4th Edition
// End of Chapter 16: the engine's foundation. One GameObject, built from a single
// component, drifting across the screen. It looks like almost nothing - but every
// idea the finished game leans on (abstract base classes, polymorphism, smart
// pointers, composition) is already here, doing real work.

#include <SFML/Graphics.hpp>
#include <memory>
#include <optional>
#include "GameObject.h"
#include "RectangleGraphics.h"

using namespace sf;

int main()
{
	RenderWindow window(VideoMode({ 1280u, 720u }), "Run!");
	window.setFramerateLimit(60);

	// Assemble a game object from parts. Notice we never wrote a "Player" class:
	// a player is just a GameObject wearing the right components.
	GameObject player;
	player.tag = "player";
	player.position = { 100.f, 300.f };
	player.size = { 60.f, 90.f };
	player.velocity = { 250.f, 0.f };   // drift right, so we can see update() working
	player.addComponent(std::make_unique<RectangleGraphics>(Color(100, 220, 120)));

	Clock clock;
	while (window.isOpen())
	{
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

		float dt = clock.restart().asSeconds();

		// Move the object, then let its components catch up. Next chapter we'll move
		// this stepping into a component of its own, but for now main() nudges it.
		player.position += player.velocity * dt;
		if (player.position.x > window.getSize().x)
		{
			player.position.x = -player.size.x;   // wrap around, off the left again
		}
		player.update(dt);

		window.clear(Color(30, 30, 46));
		player.draw(window);
		window.display();
	}

	return 0;
}
