#include <SFML/Graphics.hpp>
#include "Player.h"
#include "ZombieArena.h"
#include "TextureHolder.h"
#include "Bullet.h"
#include <cstdlib>
#include <ctime>
#include <vector>
#include <optional>
#include <format>       // std::format
#include <fstream>      // std::ifstream / std::ofstream
#include <filesystem>   // std::filesystem

using namespace sf;
namespace fs = std::filesystem;

int main()
{
    srand(static_cast<unsigned>(time(nullptr)));

    VideoMode vm = VideoMode::getDesktopMode();
    RenderWindow window(vm, "Zombie Arena", State::Fullscreen);
    Vector2f resolution(static_cast<float>(vm.size.x), static_cast<float>(vm.size.y));

    // TWO cameras: one that follows the player, one fixed for the HUD.
    View mainView(FloatRect({ 0.f, 0.f }, { resolution.x, resolution.y }));
    View hudView(FloatRect({ 0.f, 0.f }, { resolution.x, resolution.y }));

    Clock clock;
    Time gameTimeTotal;

    TextureHolder holder;
    Player player;

    // World and background (rebuilt each wave, as the arena grows)
    IntRect arena;
    int tileSize = 50;
    VertexArray background;
    Texture& textureBackground = TextureHolder::GetTexture("graphics/background_sheet.png");

    std::vector<Zombie> zombies;
    int numZombies = 0;
    int numZombiesAlive = 0;

    int wave = 0;
    int score = 0;

    std::vector<Bullet> bullets;
    float fireInterval = 0.1f;
    float timeSinceFire = fireInterval;

    Sprite spriteCrosshair(TextureHolder::GetTexture("graphics/crosshair.png"));
    spriteCrosshair.setOrigin(spriteCrosshair.getLocalBounds().getCenter());

    // Game progress
    enum class GameState { PLAYING, GAME_OVER };
    GameState state = GameState::PLAYING;

    // --- Load the saved high score with std::filesystem + a file stream ---
    int highScore = 0;
    fs::create_directories("gamedata");            // make the folder if missing
    fs::path scoreFile = "gamedata/scores.txt";
    if (fs::exists(scoreFile))
    {
        std::ifstream in(scoreFile);
        if (in)
        {
            in >> highScore;
        }
    }

    // --- HUD ---
    Font font("fonts/zombiecontrol.ttf");
    Text hudText(font, "", 50);
    hudText.setFillColor(Color::White);
    hudText.setPosition({ 20.f, 20.f });

    Text gameOverText(font, "", 70);
    gameOverText.setFillColor(Color::White);

    RectangleShape healthBar;
    healthBar.setFillColor(Color::Red);

    // Start a wave: grow the arena, rebuild the world, heal and re-center the
    // player, and spawn a bigger horde. A lambda that captures everything by
    // reference so it can set it all up.
    auto startWave = [&]()
    {
        int size = 1600 + wave * 400;              // the arena grows each wave
        arena = IntRect({ 0, 0 }, { size, size });
        tileSize = createBackground(background, arena);

        player.spawn(arena, resolution, tileSize); // re-centers AND restores health

        numZombies = 5 * wave;
        zombies = createHorde(numZombies, arena);
        numZombiesAlive = numZombies;

        bullets.clear();
        clock.restart();
    };

    // Kick off the first game
    wave = 1;
    score = 0;
    startWave();

    while (window.isOpen())
    {
        // --- Handle input ---
        while (const std::optional event = window.pollEvent())
        {
            if (event->is<Event::Closed>())
            {
                window.close();
            }

            // On the game-over screen, Enter starts a fresh game
            if (const auto* key = event->getIf<Event::KeyPressed>())
            {
                if (state == GameState::GAME_OVER && key->code == Keyboard::Key::Enter)
                {
                    state = GameState::PLAYING;
                    wave = 1;
                    score = 0;
                    startWave();
                }
            }
        }

        if (Keyboard::isKeyPressed(Keyboard::Key::Escape))
        {
            window.close();
        }

        if (state == GameState::PLAYING)
        {
            if (Keyboard::isKeyPressed(Keyboard::Key::W)) { player.moveUp(); }    else { player.stopUp(); }
            if (Keyboard::isKeyPressed(Keyboard::Key::S)) { player.moveDown(); }  else { player.stopDown(); }
            if (Keyboard::isKeyPressed(Keyboard::Key::A)) { player.moveLeft(); }  else { player.stopLeft(); }
            if (Keyboard::isKeyPressed(Keyboard::Key::D)) { player.moveRight(); } else { player.stopRight(); }
        }

        // --- Update ---
        if (state == GameState::PLAYING)
        {
            Time dt = clock.restart();
            float dtAsSeconds = dt.asSeconds();
            gameTimeTotal += dt;

            Vector2i mouseScreenPosition = Mouse::getPosition(window);
            Vector2f mouseWorldPosition = window.mapPixelToCoords(mouseScreenPosition, mainView);
            spriteCrosshair.setPosition(mouseWorldPosition);

            player.update(dtAsSeconds, mouseScreenPosition);
            Vector2f playerPosition = player.getCenter();
            mainView.setCenter(playerPosition);

            timeSinceFire += dtAsSeconds;
            if (Mouse::isButtonPressed(Mouse::Button::Left) && timeSinceFire >= fireInterval)
            {
                Bullet b;
                b.shoot(playerPosition.x, playerPosition.y,
                    mouseWorldPosition.x, mouseWorldPosition.y);
                bullets.push_back(b);
                timeSinceFire = 0.f;
            }

            for (Zombie& z : zombies)
            {
                if (z.isAlive()) { z.update(dtAsSeconds, playerPosition); }
            }

            for (Bullet& b : bullets) { b.update(dtAsSeconds); }
            std::erase_if(bullets, [](const Bullet& b) { return !b.isInFlight(); });

            // Bullets vs zombies
            for (Bullet& b : bullets)
            {
                for (Zombie& z : zombies)
                {
                    if (z.isAlive() && b.isInFlight()
                        && b.getPosition().findIntersection(z.getPosition()))
                    {
                        b.stop();
                        if (z.hit())
                        {
                            score += 10;
                            numZombiesAlive--;
                        }
                    }
                }
            }

            // Zombies vs player
            for (Zombie& z : zombies)
            {
                if (z.isAlive() && player.getPosition().findIntersection(z.getPosition()))
                {
                    player.hit(gameTimeTotal);
                }
            }

            // Cleared the wave? Straight on to a bigger one, no menu, full health.
            if (numZombiesAlive == 0)
            {
                wave++;
                startWave();
            }

            // Died? Save the high score and show the game-over screen.
            if (player.getHealth() <= 0)
            {
                state = GameState::GAME_OVER;

                if (score > highScore)
                {
                    highScore = score;
                    std::ofstream out(scoreFile);
                    if (out) { out << highScore; }
                }
            }

            // Update the HUD
            hudText.setString(std::format("Score: {}    Hi: {}    Wave: {}    Zombies: {}",
                score, highScore, wave, numZombiesAlive));
            healthBar.setSize({ static_cast<float>(player.getHealth()) * 3.f, 50.f });
            healthBar.setPosition({ 20.f, resolution.y - 70.f });
        }

        // --- Draw ---
        window.clear();

        // The world, through the moving camera
        window.setView(mainView);

        RenderStates states;
        states.texture = &textureBackground;
        window.draw(background, states);

        for (Zombie& z : zombies)
        {
            if (z.isAlive()) { window.draw(z.getSprite()); }
        }
        for (Bullet& b : bullets) { window.draw(b.getShape()); }
        window.draw(player.getSprite());
        window.draw(spriteCrosshair);

        // The HUD, through the fixed camera, so it never scrolls
        window.setView(hudView);
        window.draw(hudText);
        window.draw(healthBar);

        if (state == GameState::GAME_OVER)
        {
            gameOverText.setString(std::format(
                "GAME OVER\nScore: {}   High Score: {}\nPress Enter to play again",
                score, highScore));
            gameOverText.setOrigin(gameOverText.getLocalBounds().getCenter());
            gameOverText.setPosition({ resolution.x / 2.f, resolution.y / 2.f });
            window.draw(gameOverText);
        }

        window.display();
    }

    return 0;
}
