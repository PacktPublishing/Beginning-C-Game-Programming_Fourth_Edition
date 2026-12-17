// InputDispatcher.cpp
#include "InputDispatcher.h"

void InputDispatcher::bind(sf::Keyboard::Key key, std::function<void()> action)
{
	m_Actions[key] = std::move(action);
}

void InputDispatcher::dispatch(sf::Keyboard::Key key)
{
	auto it = m_Actions.find(key);
	if (it != m_Actions.end())
	{
		it->second();   // call the stored action - the second half of the map pair
	}
}
