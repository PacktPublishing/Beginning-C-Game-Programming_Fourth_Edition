// Timber!!! - EXTENDED VERSION
// Beginning C++ Game Programming, 4th Edition
//
// This is the expanded Timber!!! promised in Chapters 1 and 5. It is the
// finished Chapter 5 game plus the extras the book leaves for you to add:
//
//     * three drifting clouds     - the ones Chapter 2 deliberately skipped
//     * distant background trees  - cheap, convincing depth
//     * a translucent HUD panel   - so the score stays readable
//     * a frames-per-second counter
//     * a proper title screen     - written as a real game state
//
// Every one of these is built from techniques taught in Chapters 1-5, with a
// single step up: the game now tracks a GameState instead of one `paused`
// bool. That is the idea Chapter 15 puts like this - "a title screen is just
// another game state".
//
// ASSETS: none needed beyond the ones you already have. Drop this file into
// your Timber project in place of Timber.cpp. Both cloud.png and tree2.png
// are already sitting in the graphics folder, unused, waiting for you.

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

// How many clouds drift across the sky
constexpr int NUM_CLOUDS = 3;

// The three screens the game can be showing. In the book version a single
// `paused` bool did this job, but it had to mean two different things -
// "not started yet" and "you died". Naming the states separately costs us
// nothing and makes every `if` below say exactly what it means.
enum class GameState { TITLE, PLAYING, GAME_OVER };

// A cloud is three pieces of data that belong together, so we bundle them.
// An SFML 3 Sprite must be handed its texture when it is created, which is
// why we need a constructor rather than just listing the members.
struct Cloud
{
	Sprite sprite;
	float speed = 0.f;
	bool active = false;

	explicit Cloud(const Texture& texture) : sprite(texture) {}
};

int main()
{
	// Create and open a window for the game
	RenderWindow window(VideoMode({ 1920u, 1080u }), "Timber!!!", State::Fullscreen);

	// Background
	Texture textureBackground("graphics/background.png");
	Sprite spriteBackground(textureBackground);
	spriteBackground.setPosition({ 0.f, 0.f });

	// The clouds. Three of them, all sharing one texture - a texture is a
	// heavy object to hold in video memory, a Sprite is a light handle to it.
	Texture textureCloud("graphics/cloud.png");
	std::vector<Cloud> clouds;
	for (int i = 0; i < NUM_CLOUDS; i++)
	{
		clouds.push_back(Cloud(textureCloud));
	}

	// Distant trees, drawn small, high up and washed-out so they read as far
	// away. Real distant scenery loses contrast and drifts towards the color
	// of the sky - painters call it aerial perspective, and two lines of code
	// buy you a surprising amount of depth.
	Texture textureTree2("graphics/tree2.png");
	std::vector<Sprite> distantTrees;

	// x, y and scale for each distant tree, kept clear of the branches
	const float treeLayout[][3] = {
		{   60.f, 280.f, 0.50f },
		{  250.f, 430.f, 0.32f },
		{ 1680.f, 280.f, 0.50f }
	};

	for (const auto& layout : treeLayout)
	{
		Sprite tree(textureTree2);
		tree.setPosition({ layout[0], layout[1] });
		tree.setScale({ layout[2], layout[2] });
		tree.setColor(Color(200, 210, 220));
		distantTrees.push_back(tree);
	}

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

	// The gravestone - parked off-screen until it is needed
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

	// The player's score
	int score = 0;

	// A font for our text
	Font font("fonts/KOMIKAP_.ttf");
	Text messageText(font, "Press Enter to start!", 75);
	Text scoreText(font, "Score: 0", 100);
	messageText.setFillColor(Color::White);
	scoreText.setFillColor(Color::White);
	messageText.setOrigin(messageText.getLocalBounds().getCenter());
	messageText.setPosition({ 1920.f / 2.f, 1080.f / 2.f });
	scoreText.setPosition({ 20.f, 20.f });

	// The title screen text
	Text titleText(font, "TIMBER!!!", 200);
	titleText.setFillColor(Color::White);
	titleText.setOrigin(titleText.getLocalBounds().getCenter());
	titleText.setPosition({ 1920.f / 2.f, 340.f });

	Text instructionsText(font,
		"Chop with the Left and Right arrow keys\n"
		"Keep clear of the falling branches\n\n"
		"Press Enter to start        Escape to quit", 50);
	instructionsText.setFillColor(Color::White);
	instructionsText.setOrigin(instructionsText.getLocalBounds().getCenter());
	instructionsText.setPosition({ 1920.f / 2.f, 700.f });

	// A frames-per-second counter. Handy while you are tinkering: if a change
	// you make suddenly costs you frames, this is where you will see it.
	Text fpsText(font, "FPS: 0", 40);
	fpsText.setFillColor(Color::White);
	fpsText.setPosition({ 1640.f, 25.f });
	int frameCount = 0;
	float fpsTimer = 0.f;

	// A translucent panel to sit behind the score. White text on a bright
	// background is hard to read; darkening what is behind it fixes that.
	// The fourth number given to Color is alpha - 0 is invisible, 255 solid.
	RectangleShape hudPanel;
	hudPanel.setSize({ 470.f, 135.f });
	hudPanel.setPosition({ 10.f, 10.f });
	hudPanel.setFillColor(Color(0, 0, 0, 120));

	// A full-screen dimmer, used behind the title and game-over text
	RectangleShape screenDimmer;
	screenDimmer.setSize({ 1920.f, 1080.f });
	screenDimmer.setPosition({ 0.f, 0.f });
	screenDimmer.setFillColor(Color(0, 0, 0, 150));

	// The time-bar
	RectangleShape timeBar;
	float timeBarStartWidth = 400.f;
	float timeBarHeight = 80.f;
	timeBar.setSize({ timeBarStartWidth, timeBarHeight });
	timeBar.setFillColor(Color::Red);
	timeBar.setPosition({ (1920.f / 2.f) - timeBarStartWidth / 2.f, 980.f });
	float timeRemaining = 6.0f;
	float timeBarWidthPerSecond = timeBarStartWidth / timeRemaining;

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

	// Seed the random number generator once. The 3rd edition re-seeded before
	// every single cloud, which is both unnecessary and actively harmful -
	// seeding repeatedly from a clock that ticks in whole seconds hands you
	// the *same* number over and over. Seed once, at the start. Always.
	srand(static_cast<unsigned>(time(nullptr)));

	Clock clock;
	GameState state = GameState::TITLE;

	// The game loop
	while (window.isOpen())
	{
		/*
		****************************************
		Handle the player's input
		****************************************
		*/

		// SFML 3 event handling: pollEvent returns an optional event.
		// We use it to notice when a key is RELEASED, so we can chop again.
		while (const std::optional event = window.pollEvent())
		{
			if (event->is<Event::Closed>())
			{
				window.close();
			}

			if (event->is<Event::KeyReleased>() && state == GameState::PLAYING)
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

		// Start (or restart) the game. Note the guard: without it, holding
		// Enter during play would keep resetting your score to zero.
		if (Keyboard::isKeyPressed(Keyboard::Key::Enter) && state != GameState::PLAYING)
		{
			state = GameState::PLAYING;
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

		// We now take the delta time every single frame, not just while
		// playing. The clouds keep drifting behind the title screen and the
		// FPS counter keeps counting - and because the clock is restarted
		// every frame, no frame can ever inherit a huge stale dt.
		Time dt = clock.restart();

		// The frames-per-second counter. Counting frames over half a second
		// and averaging gives a steady readout; measuring a single frame
		// gives a number that flickers far too fast to read.
		frameCount++;
		fpsTimer += dt.asSeconds();
		if (fpsTimer >= 0.5f)
		{
			fpsText.setString(std::format("FPS: {}", static_cast<int>(frameCount / fpsTimer)));
			frameCount = 0;
			fpsTimer = 0.f;
		}

		// The clouds drift on every screen, title included
		for (int i = 0; i < NUM_CLOUDS; i++)
		{
			if (!clouds[i].active)
			{
				// A new cloud, off the left edge. The + 30 matters: without
				// it rand() can hand back 0 and you get a cloud nailed to
				// the sky forever.
				clouds[i].speed = static_cast<float>((rand() % 200) + 30);
				float height = static_cast<float>((rand() % 150) + (i * 60));
				clouds[i].sprite.setPosition({ -300.f, height });
				clouds[i].active = true;
			}
			else
			{
				clouds[i].sprite.setPosition({
					clouds[i].sprite.getPosition().x + (clouds[i].speed * dt.asSeconds()),
					clouds[i].sprite.getPosition().y });

				// Off the right edge? Retire it, and it is reborn next frame.
				if (clouds[i].sprite.getPosition().x > 1920)
				{
					clouds[i].active = false;
				}
			}
		}

		if (state == GameState::PLAYING)
		{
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
				state = GameState::GAME_OVER;
				acceptInput = false;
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
				state = GameState::GAME_OVER;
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

		// Furthest away first, nearest last - the painter's algorithm
		window.draw(spriteBackground);

		for (int i = 0; i < NUM_CLOUDS; i++)
		{
			window.draw(clouds[i].sprite);
		}

		for (const auto& tree : distantTrees)
		{
			window.draw(tree);
		}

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

		// The HUD only makes sense once there is a game to report on
		if (state != GameState::TITLE)
		{
			window.draw(hudPanel);
			window.draw(scoreText);
			window.draw(timeBar);
		}

		window.draw(fpsText);

		if (state == GameState::TITLE)
		{
			window.draw(screenDimmer);
			window.draw(titleText);
			window.draw(instructionsText);
		}
		else if (state == GameState::GAME_OVER)
		{
			window.draw(screenDimmer);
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
