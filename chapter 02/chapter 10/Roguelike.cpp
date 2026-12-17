#include <SFML/Graphics.hpp>
#include <optional>   // std::optional (SFML 3 events)

#include "Game.h"

using namespace sf;

int main()
{
    RenderWindow window(VideoMode({ 1920u, 1080u }), "Roguelike", State::Fullscreen);
    window.setKeyRepeatEnabled(false);

    Font font("RobotoMono-Light.ttf");
    Game game(font);

    Text hud(font, "arrows: move    R: new cave    Esc: quit", 24);
    hud.setFillColor(Color(120, 200, 120));
    hud.setPosition({ 40.f, 15.f });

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

            // One key press = one turn
            if (key->code == Keyboard::Key::Escape) { window.close(); }
            else if (key->code == Keyboard::Key::R) { game.newLevel(); }
            else if (key->code == Keyboard::Key::Up)    { game.movePlayer(0, -1); }
            else if (key->code == Keyboard::Key::Down)  { game.movePlayer(0, 1); }
            else if (key->code == Keyboard::Key::Left)  { game.movePlayer(-1, 0); }
            else if (key->code == Keyboard::Key::Right) { game.movePlayer(1, 0); }
        }

        window.clear(Color::Black);
        window.draw(hud);
        game.draw(window);
        window.display();
    }

    return 0;
}
