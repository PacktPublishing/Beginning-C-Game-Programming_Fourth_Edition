#include <SFML/Graphics.hpp>
#include "Player.h"
#include "ZombieArena.h"
#include "TextureHolder.h"
#include "Bullet.h"
#include <cstdlib>
#include <ctime>
#include <vector>
#include <optional>

using namespace sf;

int main()
{
    srand(static_cast<unsigned>(time(nullptr)));

    VideoMode vm = VideoMode::getDesktopMode();
    RenderWindow window(vm, "Zombie Arena", State::Fullscreen);
    Vector2f resolution(static_cast<float>(vm.size.x), static_cast<float>(vm.size.y));

    View mainView(FloatRect({ 0.f, 0.f }, { resolution.x, resolution.y }));

    Clock clock;
    Time gameTimeTotal;

    TextureHolder holder;
    Player player;

    IntRect arena({ 0, 0 }, { 2000, 2000 });
    VertexArray background;
    int tileSize = createBackground(background, arena);
    Texture& textureBackground = TextureHolder::GetTexture("graphics/background_sheet.png");

    player.spawn(arena, resolution, tileSize);

    int numZombies = 10;
    std::vector<Zombie> zombies = createHorde(numZombies, arena);
    int numZombiesAlive = numZombies;

    std::vector<Bullet> bullets;
    float fireInterval = 0.1f;
    float timeSinceFire = fireInterval;

    Sprite spriteCrosshair(TextureHolder::GetTexture("graphics/crosshair.png"));
    spriteCrosshair.setOrigin(spriteCrosshair.getLocalBounds().getCenter());

    while (window.isOpen())
    {
        // --- Handle input ---
        while (const std::optional event = window.pollEvent())
        {
            if (event->is<Event::Closed>())
            {
                window.close();
            }
        }
        if (Keyboard::isKeyPressed(Keyboard::Key::Escape))
        {
            window.close();
        }
        if (Keyboard::isKeyPressed(Keyboard::Key::W)) { player.moveUp(); }    else { player.stopUp(); }
        if (Keyboard::isKeyPressed(Keyboard::Key::S)) { player.moveDown(); }  else { player.stopDown(); }
        if (Keyboard::isKeyPressed(Keyboard::Key::A)) { player.moveLeft(); }  else { player.stopLeft(); }
        if (Keyboard::isKeyPressed(Keyboard::Key::D)) { player.moveRight(); } else { player.stopRight(); }

        // --- Update ---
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

        for (Bullet& b : bullets)
        {
            for (Zombie& z : zombies)
            {
                if (z.isAlive() && b.isInFlight()
                    && b.getPosition().findIntersection(z.getPosition()))
                {
                    b.stop();
                    if (z.hit()) { numZombiesAlive--; }
                }
            }
        }

        for (Zombie& z : zombies)
        {
            if (z.isAlive() && player.getPosition().findIntersection(z.getPosition()))
            {
                player.hit(gameTimeTotal);
            }
        }

        // --- Draw ---
        window.clear();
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

        window.display();
    }

    return 0;
}
