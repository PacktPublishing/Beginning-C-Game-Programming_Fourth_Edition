// SoundEngine.h - one home for all of Run!'s audio.
#pragma once
#include <SFML/Audio.hpp>

// A looping music track and a few short sound effects, gathered into a single class
// so the rest of the game just calls playJump(), playFireball(), and so on. It's the
// same sound handling we used in Timber and Zombie Arena - a SoundBuffer holds the
// raw audio, a Sound plays it - only tidied into one place.
class SoundEngine
{
public:
	SoundEngine();

	void startMusic();
	void playJump();
	void playClick();
	void playFireball();

private:
	sf::Music m_Music;

	// In SFML 3 a Sound must be handed its buffer when it is created, so every
	// buffer is declared BEFORE the Sound that uses it (members build top to bottom).
	sf::SoundBuffer m_JumpBuffer;
	sf::SoundBuffer m_ClickBuffer;
	sf::SoundBuffer m_FireballBuffer;
	sf::Sound m_Jump;
	sf::Sound m_Click;
	sf::Sound m_Fireball;
};
