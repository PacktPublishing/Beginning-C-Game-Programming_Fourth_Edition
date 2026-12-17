// Zombie Arena - Beginning C++ Game Programming, 4th Edition
// End of Chapter 12: a player who runs around a big scrolling arena, aiming
// with the mouse, with the SFML View camera tracking them.

#include <SFML/Graphics.hpp>
#include "Player.h"
#include "ZombieArena.h"
#include <cstdlib>   // srand
#include <ctime>     // time
#include <optional>  // std::optional (SFML 3 events)

using namespace sf;

int main()
{
	srand(static_cast<unsigned>(time(nullptr)));

	// Match the window to the player's desktop resolution
	VideoMode vm = VideoMode::getDesktopMode();
	RenderWindow window(vm, "Zombie Arena", State::Fullscreen);
	Vector2f resolution(static_cast<float>(vm.size.x), static_cast<float>(vm.size.y));

	// The main camera - a View the size of the screen that will follow the player
	View mainView(FloatRect({ 0.f, 0.f }, { resolution.x, resolution.y }));

	Clock clock;

	Player player;

	// The arena, deliberately bigger than the screen so the world scrolls
	IntRect arena({ 0, 0 }, { 2000, 2000 });

	// Build the tiled background and load its sprite sheet
	VertexArray background;
	int tileSize = createBackground(background, arena);
	Texture textureBackground("graphics/background_sheet.png");

	// Put the player in the middle of the arena
	player.spawn(arena, resolution, tileSize);

	while (window.isOpen())
	{
		// --- Handle input ---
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

		// WASD movement - press to move, release to stop
		if (Keyboard::isKeyPressed(Keyboard::Key::W)) { player.moveUp(); }    else { player.stopUp(); }
		if (Keyboard::isKeyPressed(Keyboard::Key::S)) { player.moveDown(); }  else { player.stopDown(); }
		if (Keyboard::isKeyPressed(Keyboard::Key::A)) { player.moveLeft(); }  else { player.stopLeft(); }
		if (Keyboard::isKeyPressed(Keyboard::Key::D)) { player.moveRight(); } else { player.stopRight(); }

		// --- Update ---
		Time dt = clock.restart();
		float dtAsSeconds = dt.asSeconds();

		// Where is the mouse, in screen pixels?
		Vector2i mouseScreenPosition = Mouse::getPosition(window);

		player.update(dtAsSeconds, mouseScreenPosition);

		// Point the camera at the player
		mainView.setCenter(player.getCenter());

		// --- Draw ---
		window.clear();

		// Everything in the world is drawn through the moving camera
		window.setView(mainView);

		// Draw the background - the sprite sheet is supplied via RenderStates
		RenderStates states;
		states.texture = &textureBackground;
		window.draw(background, states);

		window.draw(player.getSprite());

		window.display();
	}

	return 0;
}
