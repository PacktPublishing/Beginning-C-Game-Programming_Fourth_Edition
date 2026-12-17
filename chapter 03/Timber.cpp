// Timber!!! - Beginning C++ Game Programming, 4th Edition
// End of Chapter 3: a pausable game with a HUD (score + message) and a
// shrinking time-bar.

#include <SFML/Graphics.hpp>
#include <cstdlib>   // for rand() and srand()
#include <ctime>     // for time()
#include <format>    // for std::format (C++20)
#include <optional>  // used by SFML 3's event system

using namespace sf;

int main()
{
	// Create and open a window for the game
	RenderWindow window(VideoMode({ 1920u, 1080u }), "Timber!!!", State::Fullscreen);

	// Background
	Texture textureBackground("graphics/background.png");
	Sprite spriteBackground(textureBackground);
	spriteBackground.setPosition({ 0.f, 0.f });

	// Tree
	Texture textureTree("graphics/tree.png");
	Sprite spriteTree(textureTree);
	spriteTree.setPosition({ 810.f, 0.f });

	// Bee
	Texture textureBee("graphics/bee.png");
	Sprite spriteBee(textureBee);
	spriteBee.setPosition({ 0.f, 800.f });
	bool beeActive = false;
	float beeSpeed = 0.0f;

	// A font for our text
	Font font("fonts/KOMIKAP_.ttf");

	// A Text needs its font when it is created, along with a string and a size.
	Text messageText(font, "Press Enter to start!", 75);
	Text scoreText(font, "Score: 0", 100);

	messageText.setFillColor(Color::White);
	scoreText.setFillColor(Color::White);

	// Center messageText in the middle of the screen.
	messageText.setOrigin(messageText.getLocalBounds().getCenter());
	messageText.setPosition({ 1920.f / 2.f, 1080.f / 2.f });

	// The score sits in the top-left corner with a little padding.
	scoreText.setPosition({ 20.f, 20.f });

	// Seed the random number generator once
	srand(static_cast<unsigned>(time(nullptr)));

	// A clock to measure the time between frames
	Clock clock;

	// Is the game currently paused?
	bool paused = true;

	// The player's score
	int score = 0;

	// How many seconds does the player have left?
	float timeRemaining = 6.0f;

	// The time-bar: a simple red rectangle that shrinks as time runs out.
	RectangleShape timeBar;
	float timeBarStartWidth = 400.f;
	float timeBarHeight = 80.f;
	timeBar.setSize({ timeBarStartWidth, timeBarHeight });
	timeBar.setFillColor(Color::Red);
	timeBar.setPosition({ (1920.f / 2.f) - timeBarStartWidth / 2.f, 980.f });

	// Pre-calculate how many pixels of bar each second is worth
	float timeBarWidthPerSecond = timeBarStartWidth / timeRemaining;

	// The game loop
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

		if (Keyboard::isKeyPressed(Keyboard::Key::Escape))
		{
			window.close();
		}

		// Start (or restart) the game. The paused && guard means we only
		// listen for Enter while paused - otherwise pressing Enter
		// mid-game would quietly restart it!
		if (paused && Keyboard::isKeyPressed(Keyboard::Key::Enter))
		{
			paused = false;

			// Reset the time and the score
			score = 0;
			timeRemaining = 6.0f;

			// Restart the clock so the first playing frame gets a small dt,
			// not all the time that passed while the game sat paused.
			clock.restart();
		}

		/*
		****************************************
		Update the scene
		****************************************
		*/

		if (!paused)
		{
			// Measure the time that has passed since the last frame
			Time dt = clock.restart();

			// Count down the remaining time and resize the time-bar to match
			timeRemaining -= dt.asSeconds();
			timeBar.setSize({ timeBarWidthPerSecond * timeRemaining, timeBarHeight });

			// Has the player run out of time?
			if (timeRemaining <= 0.0f)
			{
				paused = true;
				messageText.setString("Out of time!!");
				messageText.setOrigin(messageText.getLocalBounds().getCenter());
				messageText.setPosition({ 1920.f / 2.f, 1080.f / 2.f });
			}

			// Set up the bee
			if (!beeActive)
			{
				beeSpeed = static_cast<float>((rand() % 200) + 200);
				float height = static_cast<float>((rand() % 500) + 500);
				spriteBee.setPosition({ 2000.f, height });
				beeActive = true;
			}
			else
			{
				// Move the bee to the left
				spriteBee.setPosition({
					spriteBee.getPosition().x - (beeSpeed * dt.asSeconds()),
					spriteBee.getPosition().y });

				if (spriteBee.getPosition().x < -100)
				{
					beeActive = false;
				}
			}

			// Update the score HUD using std::format
			scoreText.setString(std::format("Score: {}", score));
		}

		/*
		****************************************
		Draw the scene
		****************************************
		*/

		window.clear();

		window.draw(spriteBackground);
		window.draw(spriteTree);
		window.draw(spriteBee);
		window.draw(scoreText);
		window.draw(timeBar);

		// Only show the message when the game is paused
		if (paused)
		{
			window.draw(messageText);
		}

		window.display();
	}

	return 0;
}
