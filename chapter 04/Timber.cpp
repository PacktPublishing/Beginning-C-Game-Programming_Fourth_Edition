// Timber!!! - Beginning C++ Game Programming, 4th Edition
// End of Chapter 4: the tree now grows six branches that can sit on the
// left, on the right, or nowhere, driven by loops, an array, an enum,
// a switch, and our own function.

#include <SFML/Graphics.hpp>
#include <cstdlib>   // for rand() and srand()
#include <ctime>     // for time()
#include <format>    // for std::format (C++20)
#include <vector>    // for std::vector
#include <optional>  // used by SFML 3's event system

using namespace sf;

// --- Things with global scope, so updateBranches() below can reach them ---

// How many branches are on the tree
constexpr int NUM_BRANCHES = 6;

// Which side of the tree is a branch (or the player) on?
enum class side { LEFT, RIGHT, NONE };

// The side of each of the six branch slots, top (0) to bottom (5)
side branchPositions[NUM_BRANCHES];

// Function prototype - the definition lives below main()
void updateBranches();

// This is where our game starts from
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

	messageText.setOrigin(messageText.getLocalBounds().getCenter());
	messageText.setPosition({ 1920.f / 2.f, 1080.f / 2.f });
	scoreText.setPosition({ 20.f, 20.f });

	// Prepare the branch sprites. Because an SFML 3 Sprite must be given a
	// texture when it is created, we can't make a plain array of six empty
	// sprites. Instead we use a std::vector - an array that can grow - and
	// fill it with six branch sprites that all share one texture.
	Texture textureBranch("graphics/branch.png");
	std::vector<Sprite> branches;
	for (int i = 0; i < NUM_BRANCHES; i++)
	{
		branches.push_back(Sprite(textureBranch));

		// Hide each branch far off screen to begin with
		branches[i].setPosition({ -2000.f, -2000.f });

		// Set the origin to the middle of the branch itself (the graphic
		// is 440 x 80, with the branch art in its upper half), so a
		// flipped branch stays level with its slot instead of swinging away
		branches[i].setOrigin({ 220.f, 20.f });
	}

	// Start with no branches on the tree
	for (int i = 0; i < NUM_BRANCHES; i++)
	{
		branchPositions[i] = side::NONE;
	}

	// Seed the random number generator once
	srand(static_cast<unsigned>(time(nullptr)));

	// TEMPORARY: grow a few branches so we can see them this chapter.
	// In Chapter 5 we'll remove this and call updateBranches() on each chop.
	updateBranches();
	updateBranches();
	updateBranches();
	updateBranches();
	updateBranches();

	// A clock to measure the time between frames
	Clock clock;

	// Is the game currently paused?
	bool paused = true;

	// The player's score
	int score = 0;

	// How many seconds does the player have left?
	float timeRemaining = 6.0f;

	// The time-bar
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

			// Restart the clock so the first playing frame gets a small dt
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
				spriteBee.setPosition({
					spriteBee.getPosition().x - (beeSpeed * dt.asSeconds()),
					spriteBee.getPosition().y });

				if (spriteBee.getPosition().x < -100)
				{
					beeActive = false;
				}
			}

			// Update the score HUD
			scoreText.setString(std::format("Score: {}", score));

			// Position each branch sprite according to its side
			for (int i = 0; i < NUM_BRANCHES; i++)
			{
				float height = i * 150.f;

				if (branchPositions[i] == side::LEFT)
				{
					// Move the branch to the left and flip it over
					branches[i].setPosition({ 610.f, height });
					branches[i].setRotation(degrees(180.f));
				}
				else if (branchPositions[i] == side::RIGHT)
				{
					// Move the branch to the right, the right way up
					branches[i].setPosition({ 1330.f, height });
					branches[i].setRotation(degrees(0.f));
				}
				else
				{
					// Hide the branch off screen
					branches[i].setPosition({ 3000.f, height });
				}
			}
		}

		/*
		****************************************
		Draw the scene
		****************************************
		*/

		window.clear();

		window.draw(spriteBackground);

		// Draw the branches (behind the tree trunk)
		for (int i = 0; i < NUM_BRANCHES; i++)
		{
			window.draw(branches[i]);
		}

		window.draw(spriteTree);
		window.draw(spriteBee);
		window.draw(scoreText);
		window.draw(timeBar);

		if (paused)
		{
			window.draw(messageText);
		}

		window.display();
	}

	return 0;
}

// --- Function definition ---

// Move every branch down one slot, then grow a new one at the top.
void updateBranches()
{
	// Move all the branches down one position, from the bottom up
	for (int j = NUM_BRANCHES - 1; j > 0; j--)
	{
		branchPositions[j] = branchPositions[j - 1];
	}

	// Grow a new branch at slot 0: left, right, or none.
	// (No re-seeding here - we seeded once in main, so each rand() call
	//  simply gives the next value in the sequence.)
	int r = rand() % 5;
	switch (r)
	{
	case 0:
		branchPositions[0] = side::LEFT;
		break;

	case 1:
		branchPositions[0] = side::RIGHT;
		break;

	default:
		// 2, 3 or 4 - no branch, which keeps the tree looking natural
		branchPositions[0] = side::NONE;
		break;
	}
}
