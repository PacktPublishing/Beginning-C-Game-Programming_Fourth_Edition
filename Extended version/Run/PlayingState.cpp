// PlayingState.cpp
#include "PlayingState.h"
#include "Game.h"
#include "GameOverState.h"
#include "PauseState.h"
#include "Factory.h"
#include <format>
#include <cmath>
#include <ctime>

using namespace sf;

namespace
{
	constexpr float JUMP_SPEED = -900.f;
	constexpr float RUN_SPEED = 340.f;
	constexpr float GROUND_Y = 560.f;
	constexpr float DEATH_Y = 900.f;              // below the screen: you've fallen
	constexpr float BG_SCALE = 720.f / 441.f;
	constexpr float FIREBALL_SPEED = 300.f;       // how fast a fireball flies in
	constexpr float FIREBALL_SIZE = 50.f;

	// --- Extended version tuning ---
	constexpr int START_LIVES = 3;
	constexpr float KNOCKDOWN_TIME = 0.7f;        // how long you're on the floor
	constexpr float INVULN_TIME = 1.8f;           // grace period after getting up
	constexpr float BOOST_MULTIPLIER = 1.8f;
	constexpr float BOOST_TIME = 1.2f;
	constexpr float BOOST_COOLDOWN = 4.0f;

	// How much world the minimap shows, and where on screen it sits. The
	// viewport is given in FRACTIONS of the window, not pixels, so the map
	// stays in its corner whatever size the window is.
	constexpr float MAP_WIDTH = 3600.f;
	constexpr float MAP_HEIGHT = 950.f;
	constexpr float MAP_LOOK_AHEAD = 1100.f;      // bias the map forwards
}

PlayingState::PlayingState(Game& game)
	: m_Game(game)
	, m_View(FloatRect({ 0.f, 0.f }, { 1280.f, 720.f }))
	, m_Background(game.backgroundTexture())
	, m_Hud(game.font(), "", 40)
	, m_Rng(static_cast<unsigned>(std::time(nullptr)))
{
	m_Background.setScale({ BG_SCALE, BG_SCALE });
	m_Hud.setFillColor(Color::White);

	m_Lives = START_LIVES;

	// The third camera.
	//
	// This is the whole minimap, really. A View is nothing more than "which
	// rectangle of the world am I looking at" plus "where on the screen does
	// that get drawn". Point one at a very wide slice of world, squeeze it
	// into a corner of the window, and you have a map. No new class, no new
	// concept - the same tool we already use for the main camera and the HUD.
	m_MiniMap.setSize({ MAP_WIDTH, MAP_HEIGHT });
	m_MiniMap.setViewport(FloatRect({ 0.62f, 0.06f }, { 0.34f, 0.16f }));

	m_MiniMapBackdrop.setFillColor(Color(10, 12, 20, 160));

	m_Player = makePlayer({ 300.f, 100.f }, game.atlas());
	m_Player->velocity.x = RUN_SPEED;

	// A generous opening platform right under the player, then the generator takes
	// over and the gaps begin.
	m_Platforms.push_back(makePlatform({ 0.f, GROUND_Y }, { 700.f, 160.f }, game.atlas()));
	m_NextSpawnX = 700.f + 180.f;
	spawnPlatformsAhead();

	m_Input.bind(Keyboard::Key::Space, [this]()
	{
		// No jumping while you're picking yourself up off the floor
		if (m_OnGround && m_KnockdownTimer <= 0.f)
		{
			m_Player->velocity.y = JUMP_SPEED;
			m_OnGround = false;
			m_Game.sound().playJump();
		}
	});

	// The boost. Faster for a moment, then a wait before you can do it again -
	// which is what stops it being a button you simply hold down forever.
	// Because a jump carries you as far as your horizontal speed takes you,
	// boosting mid-run also clears gaps you otherwise couldn't.
	m_Input.bind(Keyboard::Key::LShift, [this]()
	{
		if (m_BoostCooldown <= 0.f && m_KnockdownTimer <= 0.f)
		{
			m_BoostTimer = BOOST_TIME;
			m_BoostCooldown = BOOST_COOLDOWN;
			m_Game.sound().playClick();
		}
	});

	// Pause. One line, because the state stack does all the work.
	m_Input.bind(Keyboard::Key::P, [this]()
	{
		m_Game.pushState(std::make_unique<PauseState>(m_Game));
	});
}

void PlayingState::updateFireballs(float dt)
{
	// Launch a new fireball every couple of seconds: it appears off the right edge,
	// at shin height, and flies left toward the runner. Jump to clear it.
	m_FireballTimer += dt;
	if (m_FireballTimer >= m_NextFireball)
	{
		m_FireballTimer = 0.f;
		std::uniform_real_distribution<float> interval(2.5f, 4.5f);
		m_NextFireball = interval(m_Rng);

		sf::Vector2f pos{ m_Player->position.x + 1000.f, GROUND_Y - FIREBALL_SIZE };
		auto fb = makeFireball(pos, m_Game.atlas());
		fb->velocity.x = -FIREBALL_SPEED;
		m_Fireballs.push_back(std::move(fb));
		m_Game.sound().playFireball();
	}

	// Move and animate each fireball, then drop any that have flown past behind us.
	for (auto& fb : m_Fireballs)
	{
		fb->position += fb->velocity * dt;
		fb->update(dt);
	}
	std::erase_if(m_Fireballs, [this](const std::unique_ptr<GameObject>& fb)
	{
		return fb->position.x + fb->size.x < m_Player->position.x - 400.f;
	});
}

void PlayingState::spawnPlatformsAhead()
{
	std::uniform_int_distribution<int> widthDist(200, 480);
	std::uniform_int_distribution<int> gapDist(150, 300);

	// Keep platforms stocked up to 2000px ahead of the player.
	float ahead = m_Player->position.x + 2000.f;
	while (m_NextSpawnX < ahead)
	{
		float width = static_cast<float>(widthDist(m_Rng));
		m_Platforms.push_back(makePlatform({ m_NextSpawnX, GROUND_Y },
			{ width, 160.f }, m_Game.atlas()));
		m_NextSpawnX += width + static_cast<float>(gapDist(m_Rng));   // then a gap
	}
}

void PlayingState::handleKeyPress(Keyboard::Key key)
{
	m_Input.dispatch(key);   // hand it to the dispatcher (Space, Shift and P are bound)
}

void PlayingState::update(float dt)
{
	// --- Run down every timer first, so the rest of the frame sees fresh values ---
	if (m_KnockdownTimer > 0.f) { m_KnockdownTimer -= dt; }
	if (m_InvulnTimer > 0.f)    { m_InvulnTimer -= dt; }
	if (m_BoostTimer > 0.f)     { m_BoostTimer -= dt; }
	if (m_BoostCooldown > 0.f)  { m_BoostCooldown -= dt; }
	m_FlashTimer += dt;

	// Decide how fast we're running this frame. Setting the velocity here,
	// every frame, rather than only when something changes, means these three
	// cases can never get out of step with each other.
	if (m_KnockdownTimer > 0.f)
	{
		m_Player->velocity.x = 0.f;              // sprawled - going nowhere
	}
	else if (m_BoostTimer > 0.f)
	{
		m_Player->velocity.x = RUN_SPEED * BOOST_MULTIPLIER;
	}
	else
	{
		m_Player->velocity.x = RUN_SPEED;
	}

	m_Player->update(dt);
	for (auto& p : m_Platforms) { p->update(dt); }

	// Landing: sit on top of any platform we're descending onto.
	m_OnGround = false;
	for (auto& p : m_Platforms)
	{
		if (m_Player->velocity.y >= 0.f &&
			m_Player->getBounds().findIntersection(p->getBounds()))
		{
			m_Player->position.y = p->position.y - m_Player->size.y;
			m_Player->velocity.y = 0.f;
			m_OnGround = true;
		}
	}

	// Stock the world ahead, and drop platforms we've left far behind so the vector
	// doesn't grow forever.
	spawnPlatformsAhead();
	std::erase_if(m_Platforms, [this](const std::unique_ptr<GameObject>& p)
	{
		return p->position.x + p->size.x < m_Player->position.x - 400.f;
	});

	updateFireballs(dt);

	m_Score = static_cast<int>(m_Player->position.x / 10.f);   // score = distance run

	// Camera follows the player's x; y stays fixed.
	m_View.setCenter({ m_Player->position.x + 200.f, 360.f });

	// Parallax background.
	float scroll = m_Player->position.x * 0.3f;
	int rectW = static_cast<int>(1280.f / BG_SCALE) + 2;
	m_Background.setTextureRect(IntRect({ static_cast<int>(scroll), 0 }, { rectW, 441 }));

	// Caught by a fireball? In this version it knocks you off your feet rather
	// than killing you outright. You lose a life and a second or so of running
	// - and while the world keeps moving, standing still is its own penalty.
	// The grace period afterwards stops a single fireball costing you two lives
	// as it finishes passing through you.
	if (m_InvulnTimer <= 0.f && m_KnockdownTimer <= 0.f)
	{
		for (auto& fb : m_Fireballs)
		{
			if (m_Player->getBounds().findIntersection(fb->getBounds()))
			{
				m_Lives--;
				m_KnockdownTimer = KNOCKDOWN_TIME;
				m_InvulnTimer = INVULN_TIME;
				m_Game.sound().playFireball();
				break;   // one fireball can only knock you down once
			}
		}
	}

	m_Hud.setString(std::format("Distance: {}    Lives: {}    {}",
		m_Score, m_Lives,
		m_BoostCooldown > 0.f
			? std::format("Boost {:.1f}", m_BoostCooldown)
			: std::string("Boost READY")));

	// Missed a jump and fell into a gap, or run out of lives? Now it's over.
	if (m_Player->position.y > DEATH_Y || m_Lives <= 0)
	{
		m_Game.changeState(std::make_unique<GameOverState>(m_Game, m_Score));
	}
}

void PlayingState::drawMiniMap()
{
	RenderWindow& w = m_Game.window();

	// Point the map a little AHEAD of the player. The map's job is to warn you
	// about what's coming, so weighting it forwards is more useful than
	// centering it politely on the runner.
	Vector2f center{ m_Player->position.x + MAP_LOOK_AHEAD, 400.f };
	m_MiniMap.setCenter(center);
	w.setView(m_MiniMap);

	// A dark panel behind the map, exactly the size of the view itself
	m_MiniMapBackdrop.setSize(m_MiniMap.getSize());
	m_MiniMapBackdrop.setOrigin(m_MiniMap.getSize() / 2.f);
	m_MiniMapBackdrop.setPosition(center);
	w.draw(m_MiniMapBackdrop);

	// Everything on the map is a plain rectangle. At this zoom level there is
	// no point drawing sprites - they would be a few pixels across - so we
	// reuse one RectangleShape and just move, resize and recolor it.
	m_MiniMapBlip.setFillColor(Color(150, 170, 190));
	for (auto& p : m_Platforms)
	{
		m_MiniMapBlip.setSize({ p->size.x, 70.f });
		m_MiniMapBlip.setPosition(p->position);
		w.draw(m_MiniMapBlip);
	}

	m_MiniMapBlip.setFillColor(Color(235, 90, 40));
	for (auto& fb : m_Fireballs)
	{
		m_MiniMapBlip.setSize({ 110.f, 110.f });
		m_MiniMapBlip.setPosition(fb->position);
		w.draw(m_MiniMapBlip);
	}

	// The player last, so nothing can be drawn over the top of it
	m_MiniMapBlip.setFillColor(Color(120, 240, 120));
	m_MiniMapBlip.setSize({ 110.f, 150.f });
	m_MiniMapBlip.setPosition(m_Player->position);
	w.draw(m_MiniMapBlip);
}

void PlayingState::draw()
{
	RenderWindow& w = m_Game.window();

	w.setView(w.getDefaultView());   // fixed: the backdrop
	w.draw(m_Background);

	w.setView(m_View);               // moving: the world
	for (auto& p : m_Platforms) { p->draw(w); }
	for (auto& fb : m_Fireballs) { fb->draw(w); }

	// Blink while invulnerable, so the player can see the grace period ticking
	// away. std::fmod gives the remainder of a division on floats - here it
	// turns a steadily rising timer into a repeating on/off pattern.
	bool hidePlayer = (m_InvulnTimer > 0.f)
		&& (std::fmod(m_FlashTimer, 0.16f) < 0.08f);
	if (!hidePlayer)
	{
		m_Player->draw(w);
	}

	drawMiniMap();                   // the third camera, in its corner

	w.setView(w.getDefaultView());   // fixed: the HUD
	m_Hud.setPosition({ 20.f, 20.f });
	w.draw(m_Hud);
}
