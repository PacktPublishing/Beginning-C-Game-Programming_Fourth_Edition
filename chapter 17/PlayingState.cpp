// PlayingState.cpp
#include "PlayingState.h"
#include "Game.h"
#include "GameOverState.h"
#include "Factory.h"
#include <format>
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

	m_Player = makePlayer({ 300.f, 100.f }, game.atlas());
	m_Player->velocity.x = RUN_SPEED;

	// A generous opening platform right under the player, then the generator takes
	// over and the gaps begin.
	m_Platforms.push_back(makePlatform({ 0.f, GROUND_Y }, { 700.f, 160.f }, game.atlas()));
	m_NextSpawnX = 700.f + 180.f;
	spawnPlatformsAhead();

	m_Input.bind(Keyboard::Key::Space, [this]()
	{
		if (m_OnGround)
		{
			m_Player->velocity.y = JUMP_SPEED;
			m_OnGround = false;
			m_Game.sound().playJump();
		}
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
	m_Input.dispatch(key);   // hand it to the dispatcher (Space is bound to jump)
}

void PlayingState::update(float dt)
{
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

	m_Hud.setString(std::format("Distance: {}", m_Score));

	// Missed a jump and fell into a gap - or got caught by a fireball? Game over.
	bool burned = false;
	for (auto& fb : m_Fireballs)
	{
		if (m_Player->getBounds().findIntersection(fb->getBounds()))
		{
			burned = true;
		}
	}
	if (m_Player->position.y > DEATH_Y || burned)
	{
		m_Game.changeState(std::make_unique<GameOverState>(m_Game, m_Score));
	}
}

void PlayingState::draw()
{
	RenderWindow& w = m_Game.window();

	w.setView(w.getDefaultView());   // fixed: the backdrop
	w.draw(m_Background);

	w.setView(m_View);               // moving: the world
	for (auto& p : m_Platforms) { p->draw(w); }
	for (auto& fb : m_Fireballs) { fb->draw(w); }
	m_Player->draw(w);

	w.setView(w.getDefaultView());   // fixed: the HUD
	m_Hud.setPosition({ 20.f, 20.f });
	w.draw(m_Hud);
}
