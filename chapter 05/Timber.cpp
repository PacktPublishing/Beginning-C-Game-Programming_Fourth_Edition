// Timber!!! - Beginning C++ Game Programming, 4th Edition
// End of Chapter 5: the finished game - chopping, a flying log, a swinging
// axe, death by branch, and sound.

#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <cstdlib>   // for rand() and srand()
#include <ctime>     // for time()
#include <format>    // for std::format (C++20)
#include <vector>    // for std::vector
#include <optional>  // for std::optional (SFML 3 events)

using namespace sf;

// --- Global scope, so updateBranches() below can reach these ---

constexpr int NUM_BRANCHES = 6;
enum class side { LEFT, RIGHT, NONE };
side branchPositions[NUM_BRANCHES];
void updateBranches();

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

	// The player
	Texture texturePlayer("graphics/player.png");
	Sprite spritePlayer(texturePlayer);
	spritePlayer.setPosition({ 580.f, 720.f });
	side playerSide = side::LEFT;

	// The gravestone - it starts hidden off-screen and only appears
	// when the player is squished
	Texture textureRIP("graphics/rip.png");
	Sprite spriteRIP(textureRIP);
	spriteRIP.setPosition({ 675.f, 2000.f });

	// The axe
	Texture textureAxe("graphics/axe.png");
	Sprite spriteAxe(textureAxe);
	spriteAxe.setPosition({ 700.f, 830.f });
	constexpr float AXE_POSITION_LEFT = 700.f;
	constexpr float AXE_POSITION_RIGHT = 1075.f;

	// The flying log
	Texture textureLog("graphics/log.png");
	Sprite spriteLog(textureLog);
	spriteLog.setPosition({ 810.f, 720.f });
	bool logActive = false;
	float logSpeedX = 0.f;       // set afresh on every chop
	float logSpeedY = -1500.f;

	// A font for our text
	Font font("fonts/KOMIKAP_.ttf");
	Text messageText(font, "Press Enter to start!", 75);
	Text scoreText(font, "Score: 0", 100);
	messageText.setFillColor(Color::White);
	scoreText.setFillColor(Color::White);
	messageText.setOrigin(messageText.getLocalBounds().getCenter());
	messageText.setPosition({ 1920.f / 2.f, 1080.f / 2.f });
	scoreText.setPosition({ 20.f, 20.f });

	// The branch sprites (a vector, since SFML 3 sprites need a texture at birth)
	Texture textureBranch("graphics/branch.png");
	std::vector<Sprite> branches;
	for (int i = 0; i < NUM_BRANCHES; i++)
	{
		branches.push_back(Sprite(textureBranch));
		branches[i].setPosition({ -2000.f, -2000.f });
		branches[i].setOrigin({ 220.f, 20.f });
	}

	// Should we currently listen for chops?
	bool acceptInput = false;

	// The sounds. Like Sprite and Text, an SFML 3 Sound needs its buffer now.
	SoundBuffer chopBuffer("sound/chop.wav");
	Sound chop(chopBuffer);
	SoundBuffer deathBuffer("sound/death.wav");
	Sound death(deathBuffer);
	SoundBuffer ootBuffer("sound/out_of_time.wav");
	Sound outOfTime(ootBuffer);

	// Seed the random number generator once
	srand(static_cast<unsigned>(time(nullptr)));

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

		// The event loop we added in Chapter 1, now doing real work:
		// as well as the window-close event, we notice when a key is
		// RELEASED, so we can accept the next chop.
		while (const std::optional event = window.pollEvent())
		{
			if (event->is<Event::Closed>())
			{
				window.close();
			}

			if (event->is<Event::KeyReleased>() && !paused)
			{
				// Ready to chop again, and hide the axe
				acceptInput = true;
				spriteAxe.setPosition({ 2000.f, spriteAxe.getPosition().y });
			}
		}

		// Quit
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
			score = 0;
			timeRemaining = 6.0f;

			// Clear every branch so the player never starts under one
			for (int i = 0; i < NUM_BRANCHES; i++)
			{
				branchPositions[i] = side::NONE;
			}

			// Hide the gravestone, place the player, ready for input
			spriteRIP.setPosition({ 675.f, 2000.f });
			spritePlayer.setPosition({ 580.f, 720.f });
			playerSide = side::LEFT;
			acceptInput = true;

			// Restart the clock so the first playing frame gets a small dt
			clock.restart();
		}

		// Handle chopping - only when we're accepting input
		if (acceptInput)
		{
			// Chop on the right
			if (Keyboard::isKeyPressed(Keyboard::Key::Right))
			{
				playerSide = side::RIGHT;
				score++;

				// Reward the player with time, but by ever less as the score climbs.
				// Note 2.f (not 2) - we want float division here, not integer!
				timeRemaining += (2.f / score) + 0.15f;

				spriteAxe.setPosition({ AXE_POSITION_RIGHT, spriteAxe.getPosition().y });
				spritePlayer.setPosition({ 1200.f, 720.f });

				updateBranches();

				// Send the log flying to the left
				spriteLog.setPosition({ 810.f, 720.f });
				logSpeedX = -5000.f;
				logActive = true;

				acceptInput = false;
				chop.play();
			}

			// Chop on the left
			if (Keyboard::isKeyPressed(Keyboard::Key::Left))
			{
				playerSide = side::LEFT;
				score++;

				timeRemaining += (2.f / score) + 0.15f;

				spriteAxe.setPosition({ AXE_POSITION_LEFT, spriteAxe.getPosition().y });
				spritePlayer.setPosition({ 580.f, 720.f });

				updateBranches();

				// Send the log flying to the right
				spriteLog.setPosition({ 810.f, 720.f });
				logSpeedX = 5000.f;
				logActive = true;

				acceptInput = false;
				chop.play();
			}
		}

		/*
		****************************************
		Update the scene
		****************************************
		*/

		if (!paused)
		{
			Time dt = clock.restart();

			timeRemaining -= dt.asSeconds();

			// Chops may have pushed the time above the six seconds the
			// bar represents - cap it so the bar never outgrows its frame
			if (timeRemaining > 6.0f)
			{
				timeRemaining = 6.0f;
			}

			timeBar.setSize({ timeBarWidthPerSecond * timeRemaining, timeBarHeight });

			if (timeRemaining <= 0.0f)
			{
				paused = true;
				messageText.setString("Out of time!!");
				messageText.setOrigin(messageText.getLocalBounds().getCenter());
				messageText.setPosition({ 1920.f / 2.f, 1080.f / 2.f });
				outOfTime.play();
			}

			// The bee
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

			// The score HUD
			scoreText.setString(std::format("Score: {}", score));

			// Position the branch sprites
			for (int i = 0; i < NUM_BRANCHES; i++)
			{
				float height = i * 150.f;

				if (branchPositions[i] == side::LEFT)
				{
					branches[i].setPosition({ 610.f, height });
					branches[i].setRotation(degrees(180.f));
				}
				else if (branchPositions[i] == side::RIGHT)
				{
					branches[i].setPosition({ 1330.f, height });
					branches[i].setRotation(degrees(0.f));
				}
				else
				{
					branches[i].setPosition({ 3000.f, height });
				}
			}

			// The flying log
			if (logActive)
			{
				spriteLog.setPosition({
					spriteLog.getPosition().x + (logSpeedX * dt.asSeconds()),
					spriteLog.getPosition().y + (logSpeedY * dt.asSeconds()) });

				// Gone off either edge? Reset it, ready for the next chop.
				if (spriteLog.getPosition().x < -100 || spriteLog.getPosition().x > 2000)
				{
					logActive = false;
					spriteLog.setPosition({ 810.f, 720.f });
				}
			}

			// Has the player been squished by the bottom branch?
			if (branchPositions[NUM_BRANCHES - 1] == playerSide)
			{
				paused = true;
				acceptInput = false;

				// Show the gravestone, hide the player
				spriteRIP.setPosition({ 525.f, 760.f });
				spritePlayer.setPosition({ 2000.f, 660.f });

				messageText.setString("SQUISHED!!");
				messageText.setOrigin(messageText.getLocalBounds().getCenter());
				messageText.setPosition({ 1920.f / 2.f, 1080.f / 2.f });

				death.play();
			}
		}

		/*
		****************************************
		Draw the scene
		****************************************
		*/

		window.clear();

		window.draw(spriteBackground);

		for (int i = 0; i < NUM_BRANCHES; i++)
		{
			window.draw(branches[i]);
		}

		window.draw(spriteTree);
		window.draw(spritePlayer);
		window.draw(spriteAxe);
		window.draw(spriteLog);
		window.draw(spriteRIP);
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

void updateBranches()
{
	// Move all the branches down one position, from the bottom up
	for (int j = NUM_BRANCHES - 1; j > 0; j--)
	{
		branchPositions[j] = branchPositions[j - 1];
	}

	// Grow a new branch at slot 0: left, right, or none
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
		branchPositions[0] = side::NONE;
		break;
	}
}
