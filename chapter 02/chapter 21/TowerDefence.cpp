// Tower Defense - Beginning C++ Game Programming, 4th Edition
// End of Chapter 21: the playable core. Grunts march left to right along five lanes;
// drag Gunners onto the grid to shoot them down before they reach your base. No
// waves or extra unit types yet - that's Chapter 22 - but the whole loop is here.

#include <SFML/Graphics.hpp>
#include <vector>
#include <optional>
#include <random>
#include <format>
#include <algorithm>

using namespace sf;

constexpr int   ROWS = 5;
constexpr int   COLS = 9;
constexpr float CELL_W = 120.f;
constexpr float CELL_H = 100.f;
constexpr float GRID_LEFT = 100.f;
constexpr float GRID_TOP = 90.f;
constexpr float GRID_RIGHT = GRID_LEFT + COLS * CELL_W;
constexpr float GRID_BOTTOM = GRID_TOP + ROWS * CELL_H;
constexpr int   GUNNER_COST = 50;

struct Enemy
{
	Vector2f pos;
	int   row;
	float health = 60.f;
	float maxHealth = 60.f;
	float speed = 34.f;
	float radius = 22.f;
	bool  alive = true;
};

struct Unit
{
	int   row, col;
	Vector2f pos;
	float fireTimer = 0.f;
};

struct Projectile
{
	Vector2f pos;
	int   row;
	bool  active = true;
};

class Game
{
public:
	Game();
	void run();

private:
	void handleEvents();
	void update(float dt);
	void render();
	void reset();
	Vector2f cellCenter(int row, int col) const;
	FloatRect cardRect() const;
	bool cellFromMouse(Vector2f m, int& row, int& col) const;

	RenderWindow m_Window;
	Font m_Font;
	std::mt19937 m_Rng{ std::random_device{}() };

	std::vector<Enemy> m_Enemies;
	std::vector<Unit> m_Units;
	std::vector<Projectile> m_Projectiles;
	bool m_Occupied[ROWS][COLS] = {};

	int  m_Gold = 150;
	int  m_Lives = 20;
	bool m_GameOver = false;

	float m_SpawnTimer = 2.f;
	float m_IncomeTimer = 0.f;
	bool  m_Dragging = false;
	Vector2f m_Mouse;
};

Game::Game()
	: m_Window(VideoMode({ 1280u, 720u }), "Tower Defense")
	, m_Font("RobotoMono-Light.ttf")
{
	m_Window.setFramerateLimit(60);
}

Vector2f Game::cellCenter(int row, int col) const
{
	return { GRID_LEFT + col * CELL_W + CELL_W / 2.f, GRID_TOP + row * CELL_H + CELL_H / 2.f };
}

FloatRect Game::cardRect() const
{
	return FloatRect({ 565.f, 610.f }, { 150.f, 92.f });
}

bool Game::cellFromMouse(Vector2f m, int& row, int& col) const
{
	if (m.x < GRID_LEFT || m.x >= GRID_RIGHT || m.y < GRID_TOP || m.y >= GRID_BOTTOM) return false;
	col = static_cast<int>((m.x - GRID_LEFT) / CELL_W);
	row = static_cast<int>((m.y - GRID_TOP) / CELL_H);
	return true;
}

void Game::reset()
{
	m_Enemies.clear();
	m_Units.clear();
	m_Projectiles.clear();
	for (int r = 0; r < ROWS; ++r) for (int c = 0; c < COLS; ++c) m_Occupied[r][c] = false;
	m_Gold = 150;
	m_Lives = 20;
	m_GameOver = false;
	m_SpawnTimer = 2.f;
	m_Dragging = false;
}

void Game::run()
{
	reset();
	Clock clock;
	while (m_Window.isOpen())
	{
		float dt = clock.restart().asSeconds();
		if (dt > 0.1f) dt = 0.1f;
		handleEvents();
		if (!m_GameOver) update(dt);
		render();
	}
}

void Game::handleEvents()
{
	m_Mouse = Vector2f(Mouse::getPosition(m_Window));
	while (const std::optional event = m_Window.pollEvent())
	{
		if (event->is<Event::Closed>()) m_Window.close();
		else if (const auto* key = event->getIf<Event::KeyPressed>())
		{
			if (key->code == Keyboard::Key::Escape) m_Window.close();
			if (key->code == Keyboard::Key::R && m_GameOver) reset();
		}
		else if (const auto* mb = event->getIf<Event::MouseButtonPressed>())
		{
			if (mb->button == Mouse::Button::Left && !m_GameOver
				&& cardRect().contains(Vector2f(mb->position)) && m_Gold >= GUNNER_COST)
			{
				m_Dragging = true;
			}
		}
		else if (const auto* mb = event->getIf<Event::MouseButtonReleased>())
		{
			if (mb->button == Mouse::Button::Left && m_Dragging)
			{
				int row, col;
				if (cellFromMouse(Vector2f(mb->position), row, col) && !m_Occupied[row][col]
					&& m_Gold >= GUNNER_COST)
				{
					Unit u; u.row = row; u.col = col; u.pos = cellCenter(row, col);
					m_Units.push_back(u);
					m_Occupied[row][col] = true;
					m_Gold -= GUNNER_COST;
				}
				m_Dragging = false;
			}
		}
	}
}

void Game::update(float dt)
{
	// Spawn a grunt every so often, in a random lane
	m_SpawnTimer -= dt;
	if (m_SpawnTimer <= 0.f)
	{
		std::uniform_int_distribution<int> rowDist(0, ROWS - 1);
		int row = rowDist(m_Rng);
		Enemy e; e.row = row;
		e.pos = { GRID_LEFT - 30.f, GRID_TOP + row * CELL_H + CELL_H / 2.f };
		m_Enemies.push_back(e);
		m_SpawnTimer = 1.6f;
	}

	// Passive income
	m_IncomeTimer += dt;
	if (m_IncomeTimer >= 4.f) { m_Gold += 25; m_IncomeTimer -= 4.f; }

	// Enemies march right; a leak past the base costs a life
	for (Enemy& e : m_Enemies)
	{
		e.pos.x += e.speed * dt;
		if (e.pos.x >= GRID_RIGHT) { e.alive = false; m_Lives--; }
	}

	// Gunners shoot at grunts approaching in their lane
	for (Unit& u : m_Units)
	{
		u.fireTimer -= dt;
		bool target = false;
		for (const Enemy& e : m_Enemies)
			if (e.alive && e.row == u.row && e.pos.x <= u.pos.x + CELL_W * 0.4f) target = true;
		if (target && u.fireTimer <= 0.f)
		{
			Projectile p; p.pos = { u.pos.x - CELL_W * 0.35f, u.pos.y }; p.row = u.row;
			m_Projectiles.push_back(p);
			u.fireTimer = 1.1f;
		}
	}

	// Projectiles fly left and damage the first grunt they meet
	for (Projectile& p : m_Projectiles)
	{
		p.pos.x -= 520.f * dt;
		if (p.pos.x < GRID_LEFT - 60.f) { p.active = false; continue; }
		for (Enemy& e : m_Enemies)
		{
			if (e.alive && e.row == p.row && std::abs(e.pos.x - p.pos.x) < e.radius + 6.f)
			{
				e.health -= 20.f;
				if (e.health <= 0.f) { e.alive = false; m_Gold += 8; }
				p.active = false;
				break;
			}
		}
	}

	std::erase_if(m_Enemies, [](const Enemy& e) { return !e.alive; });
	std::erase_if(m_Projectiles, [](const Projectile& p) { return !p.active; });

	if (m_Lives <= 0) m_GameOver = true;
}

void Game::render()
{
	m_Window.clear(Color(24, 26, 32));

	for (int r = 0; r < ROWS; ++r)
		for (int c = 0; c < COLS; ++c)
		{
			RectangleShape cell({ CELL_W - 2.f, CELL_H - 2.f });
			cell.setPosition({ GRID_LEFT + c * CELL_W + 1.f, GRID_TOP + r * CELL_H + 1.f });
			cell.setFillColor(((r + c) % 2 == 0) ? Color(40, 44, 52) : Color(46, 50, 60));
			m_Window.draw(cell);
		}

	RectangleShape base({ 8.f, GRID_BOTTOM - GRID_TOP });
	base.setPosition({ GRID_RIGHT, GRID_TOP });
	base.setFillColor(Color(120, 60, 60));
	m_Window.draw(base);

	for (const Unit& u : m_Units)
	{
		RectangleShape body({ CELL_W * 0.62f, CELL_H * 0.62f });
		body.setOrigin({ body.getSize().x / 2.f, body.getSize().y / 2.f });
		body.setPosition(u.pos);
		body.setFillColor(Color(80, 200, 120));
		m_Window.draw(body);
	}

	for (const Projectile& p : m_Projectiles)
	{
		CircleShape dot(6.f);
		dot.setOrigin({ 6.f, 6.f });
		dot.setPosition(p.pos);
		dot.setFillColor(Color(230, 240, 200));
		m_Window.draw(dot);
	}

	for (const Enemy& e : m_Enemies)
	{
		CircleShape body(e.radius);
		body.setOrigin({ e.radius, e.radius });
		body.setPosition(e.pos);
		body.setFillColor(Color(210, 90, 80));
		m_Window.draw(body);
	}

	if (m_Dragging)
	{
		RectangleShape ghost({ CELL_W * 0.62f, CELL_H * 0.62f });
		ghost.setOrigin({ ghost.getSize().x / 2.f, ghost.getSize().y / 2.f });
		ghost.setPosition(m_Mouse);
		ghost.setFillColor(Color(80, 200, 120, 150));
		m_Window.draw(ghost);
	}

	RectangleShape card({ 150.f, 92.f });
	card.setPosition(cardRect().position);
	bool afford = m_Gold >= GUNNER_COST;
	card.setFillColor(afford ? Color(50, 54, 64) : Color(38, 40, 46));
	card.setOutlineThickness(2.f);
	card.setOutlineColor(afford ? Color(80, 200, 120) : Color(70, 70, 76));
	m_Window.draw(card);
	Text label(m_Font, std::format("Gunner\n${}", GUNNER_COST), 20);
	label.setPosition({ cardRect().position.x + 14.f, cardRect().position.y + 16.f });
	label.setFillColor(afford ? Color::White : Color(120, 120, 126));
	m_Window.draw(label);

	Text hud(m_Font, std::format("Gold  {}      Lives  {}", m_Gold, m_Lives), 28);
	hud.setPosition({ 20.f, 20.f });
	hud.setFillColor(Color::White);
	m_Window.draw(hud);

	if (m_GameOver)
	{
		RectangleShape dim({ 1280.f, 720.f });
		dim.setFillColor(Color(0, 0, 0, 170));
		m_Window.draw(dim);
		Text big(m_Font, "Your base was overrun", 56);
		big.setOrigin(big.getLocalBounds().getCenter());
		big.setPosition({ 640.f, 320.f });
		big.setFillColor(Color(230, 110, 100));
		m_Window.draw(big);
		Text again(m_Font, "Press R to play again", 30);
		again.setOrigin(again.getLocalBounds().getCenter());
		again.setPosition({ 640.f, 390.f });
		again.setFillColor(Color::White);
		m_Window.draw(again);
	}

	m_Window.display();
}

int main()
{
	Game game;
	game.run();
	return 0;
}
