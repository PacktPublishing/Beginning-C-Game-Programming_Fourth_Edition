#pragma once
#include <SFML/Audio.hpp>

using namespace sf;

// The sound effects Chapter 7 leaves out.
//
// Pong ships with no sound files, so rather than send you hunting for some,
// we generate every effect in code. That is less exotic than it sounds: a
// .wav file is just a long list of numbers describing the position of a
// speaker cone, thousands of times a second, and SFML will happily take that
// list directly instead of reading it off disk.
//
// The upshot is a game with sound and not one extra asset to download.
class SoundFX
{
private:
	// The buffers own the actual audio data...
	SoundBuffer m_BlipBuffer;
	SoundBuffer m_PingBuffer;
	SoundBuffer m_TapBuffer;
	SoundBuffer m_BuzzBuffer;

	// ...and each Sound keeps a *reference* to one of them. That makes the
	// declaration order above genuinely important: members are initialized
	// top to bottom, so every buffer is built and filled before the Sound
	// that points at it exists. Swap these two blocks over and you would be
	// binding Sounds to buffers that had not been constructed yet.
	Sound m_Blip;
	Sound m_Ping;
	Sound m_Tap;
	Sound m_Buzz;

public:
	SoundFX();

	// Because the Sounds refer to *our* buffers, a copied SoundFX would have
	// Sounds still pointing at the original's buffers - and if the original
	// died first, at nothing at all. Deleting the copy operations makes that
	// mistake a compiler error instead of a crash.
	SoundFX(const SoundFX&) = delete;
	SoundFX& operator=(const SoundFX&) = delete;

	void playBatHit();
	void playScore();
	void playWall();
	void playLifeLost();
};
