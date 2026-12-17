// Timber!!! - Beginning C++ Game Programming, 4th Edition
// End of Chapter 1: open a full-screen window and draw the background.

// Include the SFML Graphics library so we can open a window and draw sprites
#include <SFML/Graphics.hpp>
#include <optional>  // a Standard Library helper used by SFML 3's event system

// Pull the SFML "sf" namespace into scope so we can write RenderWindow
// instead of sf::RenderWindow, Sprite instead of sf::Sprite, and so on.
using namespace sf;

// This is where our game starts from
int main()
{
	// Create and open a window for the game.
	// VideoMode takes the resolution as a Vector2u (width, height) - the {..}
	// braces build that vector for us - and State::Fullscreen removes the border.
	RenderWindow window(VideoMode({ 1920u, 1080u }), "Timber!!!", State::Fullscreen);

	// Load the background straight onto the GPU as a Texture.
	Texture textureBackground("graphics/background.png");

	// Create a Sprite and hand it the texture to display.
	// In SFML 3 a Sprite must be given its Texture when it is created.
	Sprite spriteBackground(textureBackground);

	// Position the sprite at the top-left corner (0, 0) so it fills the screen.
	spriteBackground.setPosition({ 0.f, 0.f });

	// The game loop - keep looping until the window is closed
	while (window.isOpen())
	{
		/*
		****************************************
		Handle the player's input
		****************************************
		*/

		// Collect this frame's events, so the OS knows we're responding.
		// (Much more on events in Chapter 5.)
		while (const std::optional event = window.pollEvent())
		{
			// Has the window been asked to close?
			if (event->is<Event::Closed>())
			{
				window.close();
			}
		}

		// If the player presses Escape, close the window (and end the game).
		if (Keyboard::isKeyPressed(Keyboard::Key::Escape))
		{
			window.close();
		}

		/*
		****************************************
		Update the scene
		****************************************
		*/

		// (Nothing moves yet - that starts in Chapter 2.)

		/*
		****************************************
		Draw the scene
		****************************************
		*/

		// Clear everything from the last frame
		window.clear();

		// Draw our game scene
		window.draw(spriteBackground);

		// Show everything we just drew
		window.display();
	}

	return 0;
}
