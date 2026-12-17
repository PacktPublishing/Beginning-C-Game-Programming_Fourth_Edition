// Timber!!! - Beginning C++ Game Programming, 4th Edition
// End of Chapter 2: a static tree, plus a bee that flies across the screen
// at a random height and speed.

#include <SFML/Graphics.hpp>
#include <cstdlib>   // for rand() and srand()
#include <ctime>     // for time()
#include <optional>  // used by SFML 3's event system

// Pull the SFML "sf" namespace into scope
using namespace sf;

// This is where our game starts from
int main()
{
	// Create and open a window for the game
	RenderWindow window(VideoMode({ 1920u, 1080u }), "Timber!!!", State::Fullscreen);

	// Load the background straight onto the GPU as a Texture, then a Sprite to show it
	Texture textureBackground("graphics/background.png");
	Sprite spriteBackground(textureBackground);
	spriteBackground.setPosition({ 0.f, 0.f });

	// Make a tree sprite
	Texture textureTree("graphics/tree.png");
	Sprite spriteTree(textureTree);
	spriteTree.setPosition({ 810.f, 0.f });

	// Prepare the bee
	Texture textureBee("graphics/bee.png");
	Sprite spriteBee(textureBee);
	spriteBee.setPosition({ 0.f, 800.f });

	// Is the bee currently moving?
	bool beeActive = false;

	// How fast can the bee fly (in pixels per second)?
	float beeSpeed = 0.0f;

	// Seed the random number generator once, using the current time.
	srand(static_cast<unsigned>(time(nullptr)));

	// A clock to measure the time that passes between frames
	Clock clock;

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

		// If the player presses Escape, close the window
		if (Keyboard::isKeyPressed(Keyboard::Key::Escape))
		{
			window.close();
		}

		/*
		****************************************
		Update the scene
		****************************************
		*/

		// Measure the time that has passed since the last frame
		Time dt = clock.restart();

		// Set up the bee
		if (!beeActive)
		{
			// How fast is the bee this time? (200 to 399 pixels per second)
			beeSpeed = static_cast<float>((rand() % 200) + 200);

			// How high is the bee this time?
			float height = static_cast<float>((rand() % 500) + 500);

			// Start it just off the right-hand edge of the screen
			spriteBee.setPosition({ 2000.f, height });
			beeActive = true;
		}
		else
		{
			// Move the bee to the left, scaled by the time the last frame took
			spriteBee.setPosition({
				spriteBee.getPosition().x - (beeSpeed * dt.asSeconds()),
				spriteBee.getPosition().y });

			// Has the bee flown off the left-hand edge of the screen?
			if (spriteBee.getPosition().x < -100)
			{
				// Set it up to be a whole new bee next frame
				beeActive = false;
			}
		}

		/*
		****************************************
		Draw the scene
		****************************************
		*/

		// Clear everything from the last frame
		window.clear();

		// Draw the background, then the tree, then the bee (order matters)
		window.draw(spriteBackground);
		window.draw(spriteTree);
		window.draw(spriteBee);

		// Show everything we just drew
		window.display();
	}

	return 0;
}
