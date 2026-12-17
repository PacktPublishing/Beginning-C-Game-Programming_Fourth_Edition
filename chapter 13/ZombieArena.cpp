// Zombie Arena - Beginning C++ Game Programming, 4th Edition
// End of Chapter 13: textures are loaded once and shared through the
// TextureHolder, and a horde of ten zombies chases the player.

#include <SFML/Graphics.hpp>
#include "Player.h"
#include "ZombieArena.h"
#include "TextureHolder.h"
#include <cstdlib>   // srand
#include <ctime>     // time
#include <vector>    // std::vector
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

	// The one shared texture store. It MUST exist before we create anything
	// that asks it for a texture (like the Player, just below).
	TextureHolder holder;

	Player player;

	// The arena, deliberately bigger than the screen so the world scrolls
	IntRect arena({ 0, 0 }, { 2000, 2000 });

	// Build the tiled background and borrow its sprite sheet from the holder
	VertexArray background;
	int tileSize = createBackground(background, arena);
	Texture& textureBackground = TextureHolder::GetTexture("graphics/background_sheet.png");

	// Put the player in the middle of the arena
	player.spawn(arena, resolution, tileSize);

	// The horde - ten zombies spread around the edges of the arena
	int numZombies = 10;
	std::vector<Zombie> zombies = createHorde(numZombies, arena);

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

		// Point the camera at the player, and tell every zombie where they are
		Vector2f playerPosition = player.getCenter();
		mainView.setCenter(playerPosition);

		for (Zombie& z : zombies)
		{
			if (z.isAlive()) { z.update(dtAsSeconds, playerPosition); }
		}

		// --- Draw ---
		window.clear();

		// Everything in the world is drawn through the moving camera
		window.setView(mainView);

		// Draw the background - the sprite sheet is supplied via RenderStates
		RenderStates states;
		states.texture = &textureBackground;
		window.draw(background, states);

		// The horde, then the player on top
		for (Zombie& z : zombies)
		{
			if (z.isAlive()) { window.draw(z.getSprite()); }
		}

		window.draw(player.getSprite());

		window.display();
	}

	return 0;
}
