// InputDispatcher.h - maps keys to actions, so main() doesn't drown in if-statements.
#pragma once
#include <SFML/Window.hpp>
#include <functional>
#include <map>

// A tiny piece of architecture with a big payoff. Instead of a growing tangle of
// "if this key, do that" in the game loop, we BIND a key to an action once, then
// just ask the dispatcher to run whatever is bound to a key when it's pressed.
//
// The action is a std::function<void()> - a modern, type-safe way to store "some
// callable thing that takes nothing and returns nothing". It can hold a lambda, a
// free function, anything you can call. This is the grown-up replacement for the
// old C-style function pointers, and it's what makes flexible input wiring easy.
class InputDispatcher
{
public:
	// Remember: "when this key is pressed, run this action."
	void bind(sf::Keyboard::Key key, std::function<void()> action);

	// A key was pressed - run whatever is bound to it (if anything).
	void dispatch(sf::Keyboard::Key key);

private:
	std::map<sf::Keyboard::Key, std::function<void()>> m_Actions;
};
