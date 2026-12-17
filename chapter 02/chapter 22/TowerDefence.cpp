// Tower Defense - Beginning C++ Game Programming, 4th Edition
// The book's one vibe-coded project: a lane-based tower defense built entirely from
// SFML shapes. Enemies march left to right along five lanes; drag units from the
// palette onto the grid to stop them reaching your base on the right. Survive ten
// waves to win.

#include <SFML/Graphics.hpp>
#include <vector>
#include <optional>
#include <random>
#include <format>
#include <algorithm>

using namespace sf;

// ---- The playing field -----------------------------------------------------------
constexpr int   ROWS = 5;
constexpr int   COLS = 9;
constexpr float CELL_W = 120.f;
constexpr float CELL_H = 100.f;
constexpr float GRID_LEFT = 100.f;
constexpr float GRID_TOP = 90.f;
constexpr float GRID_RIGHT = GRID_LEFT + COLS * CELL_W;   // enemies past here = a leak
constexpr float GRID_BOTTOM = GRID_TOP + ROWS * CELL_H;
constexpr int   MAX_WAVES = 10;

// ---- Kinds of things -------------------------------------------------------------
enum class UnitType { Gunner, Wall, Frost, Cannon };
enum class EnemyType { Grunt, Runner, Tank };
enum class GameState { Playing, Won, Lost };

// The fixed stats for each kind of unit, looked up once and reused.
struct UnitDef
{
	int   cost;
	float health;
	float fireRate;   // seconds between shots
	float damage;
	bool  shoots;
	bool  slows;      // frost: projectiles slow the enemy
	bool  pierce;     // cannon: projectile passes through several enemies
	Color color;
	const char* name;
};

UnitDef unitDef(UnitType t)
{
	switch (t)
	{
	case UnitType::Gunner: return { 50,  100.f, 1.1f, 20.f, true,  false, false, Color(80, 200, 120), "Gunner" };
	case UnitType::Wall:   return { 50,  520.f, 0.f,  0.f,  false, false, false, Color(150, 150, 160), "Wall" };
	case UnitType::Frost:  return { 75,  90.f,  1.8f, 8.f,  true,  true,  false, Color(90, 190, 220), "Frost" };
	case UnitType::Cannon: return { 150, 130.f, 3.0f, 70.f, true,  false, true,  Color(230, 150, 60), "Cannon" };
	}
	return {};
}

struct EnemyDef
{
	float health;
	float speed;      // pixels/second moving right
	float radius;
	float meleeDps;   // damage per second dealt to a unit it is eating
	Color color;
};

EnemyDef enemyDef(EnemyType t)
{
	switch (t)
	{
	case EnemyType::Grunt:  return { 60.f,  34.f, 22.f, 20.f, Color(210, 90, 80) };
	case EnemyType::Runner: return { 40.f,  64.f, 17.f, 15.f, Color(220, 200, 90) };
	case EnemyType::Tank:   return { 240.f, 20.f, 30.f, 30.f, Color(160, 90, 180) };
	}
	return {};
}

struct Enemy
{
	Vector2f pos;
	int   row;
	float health;
	float maxHealth;
	float speed;
	float radius;
	float meleeDps;
	float slow = 0.f;     // seconds of slow remaining
	bool  alive = true;
	Color color;
};

struct Unit
{
	UnitType type;
	int   row, col;
	Vector2f pos;         // cell center
	float health;
	float maxHealth;
	float fireTimer = 0.f;
	bool  alive = true;
};

struct Projectile
{
	Vector2f pos;
	int   row;
	float speed;          // magnitude; always travels left
	float damage;
	bool  slows;
	int   pierce;         // how many more enemies it can hit
	bool  active = true;
	Color color;
};

// ---- The game --------------------------------------------------------------------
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
	void startBreak(float seconds);
	void beginWave();
	void spawnEnemy();
	EnemyType rollEnemyType();
	void placeUnit(int row, int col, UnitType type);

	Vector2f cellCenter(int row, int col) const;
	FloatRect cardRect(int i) const;
	bool  cellFromMouse(Vector2f m, int& row, int& col) const;

	void drawHealthBar(Vector2f centerTop, float w, float frac, Color fill);

	RenderWindow m_Window;
	Font m_Font;
	std::mt19937 m_Rng{ std::random_device{}() };

	std::vector<Enemy> m_Enemies;
	std::vector<Unit> m_Units;
	std::vector<Projectile> m_Projectiles;
	bool m_Occupied[ROWS][COLS] = {};

	int m_Gold = 175;
	int m_Lives = 20;
	int m_Wave = 0;

	GameState m_State = GameState::Playing;

	bool  m_InBreak = true;
	float m_BreakTimer = 8.f;      // grace period before wave 1
	int   m_ToSpawn = 0;
	float m_SpawnTimer = 0.f;
	float m_SpawnInterval = 0.8f;

	float m_IncomeTimer = 0.f;     // passive gold drip

	int m_Dragging = -1;           // index into m_Palette, or -1
	Vector2f m_Mouse;

	UnitType m_Palette[4] = { UnitType::Gunner, UnitType::Wall, UnitType::Frost, UnitType::Cannon };
};

Game::Game()
	: m_Window(VideoMode({ 1280u, 720u }), "Tower Defense")
	, m_Font("RobotoMono-Light.ttf")
{
	m_Window.setFramerateLimit(60);
}

Vector2f Game::cellCenter(int row, int col) const
{
	return { GRID_LEFT + col * CELL_W + CELL_W / 2.f,
			 GRID_TOP + row * CELL_H + CELL_H / 2.f };
}

FloatRect Game::cardRect(int i) const
{
	const float w = 150.f, h = 92.f, gap = 30.f;
	const float total = 4 * w + 3 * gap;
	const float x0 = (1280.f - total) / 2.f;
	return FloatRect({ x0 + i * (w + gap), 610.f }, { w, h });
}

bool Game::cellFromMouse(Vector2f m, int& row, int& col) const
{
	if (m.x < GRID_LEFT || m.x >= GRID_RIGHT || m.y < GRID_TOP || m.y >= GRID_BOTTOM)
	{
		return false;
	}
	col = static_cast<int>((m.x - GRID_LEFT) / CELL_W);
	row = static_cast<int>((m.y - GRID_TOP) / CELL_H);
	return true;
}

void Game::reset()
{
	m_Enemies.clear();
	m_Units.clear();
	m_Projectiles.clear();
	for (int r = 0; r < ROWS; ++r)
		for (int c = 0; c < COLS; ++c)
			m_Occupied[r][c] = false;

	m_Gold = 175;
	m_Lives = 20;
	m_Wave = 0;
	m_State = GameState::Playing;
	m_Dragging = -1;
	m_IncomeTimer = 0.f;
	startBreak(8.f);
}

void Game::startBreak(float seconds)
{
	m_InBreak = true;
	m_BreakTimer = seconds;
}

void Game::beginWave()
{
	m_InBreak = false;
	m_Wave++;
	m_ToSpawn = 6 + m_Wave * 2;                                  // more each wave
	m_SpawnInterval = std::max(0.35f, 0.9f - m_Wave * 0.05f);   // and faster
	m_SpawnTimer = 0.f;
}

EnemyType Game::rollEnemyType()
{
	std::uniform_int_distribution<int> d(0, 99);
	int r = d(m_Rng);
	if (m_Wave >= 6 && r < 22) return EnemyType::Tank;
	if (m_Wave >= 3 && r < 50) return EnemyType::Runner;
	return EnemyType::Grunt;
}

void Game::spawnEnemy()
{
	std::uniform_int_distribution<int> rowDist(0, ROWS - 1);
	int row = rowDist(m_Rng);
	EnemyDef def = enemyDef(rollEnemyType());

	Enemy e;
	e.row = row;
	e.pos = { GRID_LEFT - 30.f, GRID_TOP + row * CELL_H + CELL_H / 2.f };
	e.health = e.maxHealth = def.health;
	e.speed = def.speed;
	e.radius = def.radius;
	e.meleeDps = def.meleeDps;
	e.color = def.color;
	m_Enemies.push_back(e);
}

void Game::placeUnit(int row, int col, UnitType type)
{
	UnitDef def = unitDef(type);
	Unit u;
	u.type = type;
	u.row = row;
	u.col = col;
	u.pos = cellCenter(row, col);
	u.health = u.maxHealth = def.health;
	m_Units.push_back(u);
	m_Occupied[row][col] = true;
	m_Gold -= def.cost;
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
		if (m_State == GameState::Playing) update(dt);
		render();
	}
}

void Game::handleEvents()
{
	m_Mouse = Vector2f(Mouse::getPosition(m_Window));

	while (const std::optional event = m_Window.pollEvent())
	{
		if (event->is<Event::Closed>())
		{
			m_Window.close();
		}
		else if (const auto* key = event->getIf<Event::KeyPressed>())
		{
			if (key->code == Keyboard::Key::Escape) m_Window.close();
			if (key->code == Keyboard::Key::R && m_State != GameState::Playing) reset();
		}
		else if (const auto* mb = event->getIf<Event::MouseButtonPressed>())
		{
			if (mb->button == Mouse::Button::Left && m_State == GameState::Playing)
			{
				Vector2f p(mb->position);
				for (int i = 0; i < 4; ++i)
				{
					if (cardRect(i).contains(p) && m_Gold >= unitDef(m_Palette[i]).cost)
					{
						m_Dragging = i;
					}
				}
			}
		}
		else if (const auto* mb = event->getIf<Event::MouseButtonReleased>())
		{
			if (mb->button == Mouse::Button::Left && m_Dragging != -1)
			{
				Vector2f p(mb->position);
				int row, col;
				UnitType type = m_Palette[m_Dragging];
				if (cellFromMouse(p, row, col) && !m_Occupied[row][col]
					&& m_Gold >= unitDef(type).cost)
				{
					placeUnit(row, col, type);
				}
				m_Dragging = -1;
			}
		}
	}
}

void Game::update(float dt)
{
	// --- Waves: spawn during a wave, rest during a break ---
	if (m_InBreak)
	{
		m_BreakTimer -= dt;
		if (m_BreakTimer <= 0.f) beginWave();
	}
	else
	{
		m_SpawnTimer -= dt;
		if (m_SpawnTimer <= 0.f && m_ToSpawn > 0)
		{
			spawnEnemy();
			m_ToSpawn--;
			m_SpawnTimer = m_SpawnInterval;
		}
		// Wave cleared when nothing left to spawn and the field is empty
		if (m_ToSpawn == 0 && m_Enemies.empty())
		{
			if (m_Wave >= MAX_WAVES) { m_State = GameState::Won; return; }
			startBreak(6.f);
		}
	}

	// --- Passive income ---
	m_IncomeTimer += dt;
	if (m_IncomeTimer >= 4.f) { m_Gold += 25; m_IncomeTimer -= 4.f; }

	// --- Enemies: move, unless blocked by a unit they can eat ---
	for (Enemy& e : m_Enemies)
	{
		// Is a live unit sitting in front of this enemy in the same row?
		Unit* blocker = nullptr;
		for (Unit& u : m_Units)
		{
			if (u.alive && u.row == e.row
				&& u.pos.x >= e.pos.x - 10.f
				&& e.pos.x + e.radius >= u.pos.x - CELL_W * 0.35f)
			{
				if (!blocker || u.pos.x < blocker->pos.x) blocker = &u;
			}
		}

		if (blocker)
		{
			blocker->health -= e.meleeDps * dt;            // eat the unit
			if (blocker->health <= 0.f) blocker->alive = false;
		}
		else
		{
			float speed = (e.slow > 0.f) ? e.speed * 0.5f : e.speed;
			e.pos.x += speed * dt;
		}

		if (e.slow > 0.f) e.slow -= dt;

		if (e.pos.x >= GRID_RIGHT)                          // reached the base
		{
			e.alive = false;
			m_Lives--;
		}
	}

	// Clear cells of any units that just died, then remove them
	std::erase_if(m_Units, [&](const Unit& u)
	{
		if (!u.alive) { m_Occupied[u.row][u.col] = false; return true; }
		return false;
	});

	// --- Units: shoot at the nearest enemy approaching from the left ---
	for (Unit& u : m_Units)
	{
		UnitDef def = unitDef(u.type);
		if (!def.shoots) continue;

		u.fireTimer -= dt;

		bool target = false;                               // any enemy to shoot at?
		for (const Enemy& e : m_Enemies)
			if (e.alive && e.row == u.row && e.pos.x <= u.pos.x + CELL_W * 0.4f)
				target = true;

		if (target && u.fireTimer <= 0.f)
		{
			Projectile p;
			p.pos = { u.pos.x - CELL_W * 0.35f, u.pos.y };
			p.row = u.row;
			p.speed = 520.f;
			p.damage = def.damage;
			p.slows = def.slows;
			p.pierce = def.pierce ? 3 : 1;
			p.color = def.slows ? Color(140, 220, 240)
				: def.pierce ? Color(240, 170, 80) : Color(230, 240, 200);
			m_Projectiles.push_back(p);
			u.fireTimer = def.fireRate;
		}
	}

	// --- Projectiles: fly left, damage enemies in their row ---
	for (Projectile& p : m_Projectiles)
	{
		p.pos.x -= p.speed * dt;
		if (p.pos.x < GRID_LEFT - 60.f) { p.active = false; continue; }

		for (Enemy& e : m_Enemies)
		{
			if (!e.alive || e.row != p.row) continue;
			if (std::abs(e.pos.x - p.pos.x) < e.radius + 6.f)
			{
				e.health -= p.damage;
				if (p.slows) e.slow = 2.5f;
				if (e.health <= 0.f) { e.alive = false; m_Gold += 8; }
				if (--p.pierce <= 0) { p.active = false; break; }
			}
		}
	}

	std::erase_if(m_Enemies, [](const Enemy& e) { return !e.alive; });
	std::erase_if(m_Projectiles, [](const Projectile& p) { return !p.active; });

	if (m_Lives <= 0) m_State = GameState::Lost;
}

void Game::drawHealthBar(Vector2f centerTop, float w, float frac, Color fill)
{
	frac = std::clamp(frac, 0.f, 1.f);
	RectangleShape bg({ w, 5.f });
	bg.setOrigin({ w / 2.f, 0.f });
	bg.setPosition(centerTop);
	bg.setFillColor(Color(0, 0, 0, 160));
	m_Window.draw(bg);

	RectangleShape bar({ w * frac, 5.f });
	bar.setOrigin({ w / 2.f, 0.f });
	bar.setPosition(centerTop);
	bar.setFillColor(fill);
	m_Window.draw(bar);
}

void Game::render()
{
	m_Window.clear(Color(24, 26, 32));

	// --- The grid ---
	for (int r = 0; r < ROWS; ++r)
	{
		for (int c = 0; c < COLS; ++c)
		{
			RectangleShape cell({ CELL_W - 2.f, CELL_H - 2.f });
			cell.setPosition({ GRID_LEFT + c * CELL_W + 1.f, GRID_TOP + r * CELL_H + 1.f });
			cell.setFillColor(((r + c) % 2 == 0) ? Color(40, 44, 52) : Color(46, 50, 60));
			m_Window.draw(cell);
		}
	}
	// The base you defend: a strip down the right edge of the grid
	RectangleShape base({ 8.f, GRID_BOTTOM - GRID_TOP });
	base.setPosition({ GRID_RIGHT, GRID_TOP });
	base.setFillColor(Color(120, 60, 60));
	m_Window.draw(base);

	// --- Units ---
	for (const Unit& u : m_Units)
	{
		UnitDef def = unitDef(u.type);
		RectangleShape body({ CELL_W * 0.62f, CELL_H * 0.62f });
		body.setOrigin({ body.getSize().x / 2.f, body.getSize().y / 2.f });
		body.setPosition(u.pos);
		body.setFillColor(def.color);
		m_Window.draw(body);

		if (def.shoots)   // a little barrel pointing left, toward the enemies
		{
			RectangleShape barrel({ 14.f, 8.f });
			barrel.setOrigin({ 14.f, 4.f });
			barrel.setPosition({ u.pos.x - CELL_W * 0.31f, u.pos.y });
			barrel.setFillColor(Color(30, 30, 34));
			m_Window.draw(barrel);
		}
		if (u.health < u.maxHealth)
			drawHealthBar({ u.pos.x, u.pos.y - CELL_H * 0.42f }, CELL_W * 0.6f,
				u.health / u.maxHealth, Color(90, 210, 110));
	}

	// --- Projectiles ---
	for (const Projectile& p : m_Projectiles)
	{
		CircleShape dot(6.f);
		dot.setOrigin({ 6.f, 6.f });
		dot.setPosition(p.pos);
		dot.setFillColor(p.color);
		m_Window.draw(dot);
	}

	// --- Enemies ---
	for (const Enemy& e : m_Enemies)
	{
		CircleShape body(e.radius);
		body.setOrigin({ e.radius, e.radius });
		body.setPosition(e.pos);
		body.setFillColor(e.color);
		if (e.slow > 0.f) { body.setOutlineThickness(3.f); body.setOutlineColor(Color(140, 220, 240)); }
		m_Window.draw(body);
		drawHealthBar({ e.pos.x, e.pos.y - e.radius - 10.f }, e.radius * 2.f,
			e.health / e.maxHealth, Color(210, 90, 90));
	}

	// --- Drag ghost + target highlight ---
	if (m_Dragging != -1)
	{
		int row, col;
		if (cellFromMouse(m_Mouse, row, col))
		{
			bool ok = !m_Occupied[row][col];
			RectangleShape hl({ CELL_W - 2.f, CELL_H - 2.f });
			hl.setPosition({ GRID_LEFT + col * CELL_W + 1.f, GRID_TOP + row * CELL_H + 1.f });
			hl.setFillColor(ok ? Color(90, 200, 120, 70) : Color(210, 80, 80, 70));
			m_Window.draw(hl);
		}
		UnitDef def = unitDef(m_Palette[m_Dragging]);
		RectangleShape ghost({ CELL_W * 0.62f, CELL_H * 0.62f });
		ghost.setOrigin({ ghost.getSize().x / 2.f, ghost.getSize().y / 2.f });
		ghost.setPosition(m_Mouse);
		ghost.setFillColor(Color(def.color.r, def.color.g, def.color.b, 150));
		m_Window.draw(ghost);
	}

	// --- Palette ---
	for (int i = 0; i < 4; ++i)
	{
		UnitDef def = unitDef(m_Palette[i]);
		FloatRect rc = cardRect(i);
		bool afford = m_Gold >= def.cost;

		RectangleShape card({ rc.size.x, rc.size.y });
		card.setPosition(rc.position);
		card.setFillColor(afford ? Color(50, 54, 64) : Color(38, 40, 46));
		card.setOutlineThickness(2.f);
		card.setOutlineColor(afford ? def.color : Color(70, 70, 76));
		m_Window.draw(card);

		RectangleShape swatch({ 34.f, 34.f });
		swatch.setPosition({ rc.position.x + 14.f, rc.position.y + 14.f });
		swatch.setFillColor(afford ? def.color : Color(def.color.r / 2, def.color.g / 2, def.color.b / 2));
		m_Window.draw(swatch);

		Text label(m_Font, def.name, 20);
		label.setPosition({ rc.position.x + 58.f, rc.position.y + 14.f });
		label.setFillColor(afford ? Color::White : Color(120, 120, 126));
		m_Window.draw(label);

		Text cost(m_Font, std::format("${}", def.cost), 20);
		cost.setPosition({ rc.position.x + 58.f, rc.position.y + 44.f });
		cost.setFillColor(afford ? Color(240, 220, 120) : Color(120, 120, 90));
		m_Window.draw(cost);
	}

	// --- HUD ---
	Text hud(m_Font, std::format("Gold  {}      Lives  {}      Wave  {}/{}",
		m_Gold, m_Lives, m_Wave, MAX_WAVES), 28);
	hud.setPosition({ 20.f, 20.f });
	hud.setFillColor(Color::White);
	m_Window.draw(hud);

	if (m_InBreak && m_State == GameState::Playing)
	{
		Text warn(m_Font, std::format("Wave {} incoming in {:.0f}s", m_Wave + 1, m_BreakTimer), 26);
		warn.setPosition({ 760.f, 24.f });
		warn.setFillColor(Color(240, 200, 120));
		m_Window.draw(warn);
	}

	// --- End screens ---
	if (m_State != GameState::Playing)
	{
		RectangleShape dim({ 1280.f, 720.f });
		dim.setFillColor(Color(0, 0, 0, 170));
		m_Window.draw(dim);

		Text big(m_Font, m_State == GameState::Won ? "You held the line!" : "Your base was overrun", 56);
		big.setOrigin(big.getLocalBounds().getCenter());
		big.setPosition({ 640.f, 320.f });
		big.setFillColor(m_State == GameState::Won ? Color(120, 220, 140) : Color(230, 110, 100));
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
