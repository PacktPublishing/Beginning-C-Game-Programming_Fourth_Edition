// SoundEngine.cpp
#include "SoundEngine.h"

SoundEngine::SoundEngine()
	: m_JumpBuffer("sound/jump.wav")             // constructors throw if a file is missing
	, m_ClickBuffer("sound/click.wav")
	, m_FireballBuffer("sound/fireballLaunch.wav")
	, m_Jump(m_JumpBuffer)                        // each Sound is tied to its buffer here
	, m_Click(m_ClickBuffer)
	, m_Fireball(m_FireballBuffer)
{
	if (m_Music.openFromFile("music/music.wav"))
	{
		m_Music.setLooping(true);                // SFML 3: setLooping (renamed from setLoop)
	}
}

void SoundEngine::startMusic() { m_Music.play(); }
void SoundEngine::playJump() { m_Jump.play(); }
void SoundEngine::playClick() { m_Click.play(); }
void SoundEngine::playFireball() { m_Fireball.play(); }
