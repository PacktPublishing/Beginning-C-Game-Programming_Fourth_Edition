#include <SFML/Graphics.hpp>
#include <optional>   // std::optional (SFML 3 events)
#include <format>     // std::format (C++20)

#include "Game.h"

using namespace sf;

int main()
{
    RenderWindow window(VideoMode({ 1920u, 1080u }), "Roguelike", State::Fullscreen);
    window.setKeyRepeatEnabled(false);

    Font font("RobotoMono-Light.ttf");
    Game game(font);

    Text hud(font, "", 24);
    hud.setFillColor(Color(120, 200, 120));
    hud.setPosition({ 40.f, 15.f });

    Text message(font, "", 60);
    message.setFillColor(Color::White);

    while (window.isOpen())
    {
        while (const std::optional event = window.pollEvent())
        {
            if (event->is<Event::Closed>())
            {
                window.close();
            }

            const auto* key = event->getIf<Event::KeyPressed>();
            if (!key)
            {
                continue;
            }

            if (key->code == Keyboard::Key::Escape)
            {
                window.close();
            }
            else if (game.playerDead() || game.escaped())
            {
                if (key->code == Keyboard::Key::Enter)
                {
                    game.reset();
                }
            }
            else
            {
                // One arrow key = one turn
                if (key->code == Keyboard::Key::Up)    { game.movePlayer(0, -1); }
                if (key->code == Keyboard::Key::Down)  { game.movePlayer(0, 1); }
                if (key->code == Keyboard::Key::Left)  { game.movePlayer(-1, 0); }
                if (key->code == Keyboard::Key::Right) { game.movePlayer(1, 0); }
            }
        }

        window.clear(Color::Black);

        hud.setString(std::format("HP: {}/{}    Depth: {}/{}    arrows: move / attack    Esc: quit",
            game.playerHp(), Player::MAX_HP, game.depth(), Game::DEPTH_TO_WIN));
        window.draw(hud);

        game.draw(window);

        if (game.playerDead() || game.escaped())
        {
            message.setString(game.escaped()
                ? "You escaped the dungeon! You win!   -   Enter to play again"
                : std::format("You died on depth {}.   -   Enter to try again", game.depth()));
            message.setOrigin(message.getLocalBounds().getCenter());
            message.setPosition({ 1920.f / 2.f, 1000.f });
            window.draw(message);
        }

        window.display();
    }

    return 0;
}
