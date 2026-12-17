#include "SoundFX.h"
#include <cmath>
#include <cstdint>
#include <vector>

// An anonymous namespace: everything inside is private to this file, which is
// exactly what we want for a helper nobody else needs to know about.
namespace
{
	// CD quality - 44,100 numbers describe one second of sound
	constexpr unsigned int SAMPLE_RATE = 44100;

	// Build one short tone and hand it back as a ready-to-play buffer.
	//
	// Each sample is the height of the speaker cone at one instant. Feed the
	// speaker a rising and falling sine wave 760 times a second and the ear
	// hears a note at 760Hz. Two dials shape the character of the result:
	//
	//   decay - how fast the note fades. Without a fade, the sound would stop
	//           dead mid-wave and you would hear an ugly click.
	//   harsh - a smooth sine is a clean musical tone; squaring it off into a
	//           hard on/off square wave gives the rasp we want for "you lost".
	SoundBuffer makeTone(float frequency, float seconds, float decay, bool harsh)
	{
		const std::size_t sampleCount =
			static_cast<std::size_t>(SAMPLE_RATE * seconds);

		std::vector<std::int16_t> samples(sampleCount);

		for (std::size_t i = 0; i < sampleCount; i++)
		{
			// How many seconds into the sound this sample sits
			const float t = static_cast<float>(i) / SAMPLE_RATE;

			// 6.283185 is 2 * pi - one full turn around a circle, which is
			// one complete cycle of the wave
			const float wave = std::sin(6.283185f * frequency * t);
			const float shaped = harsh ? (wave >= 0.f ? 1.f : -1.f) : wave;

			// Fade the volume away over the length of the sound
			const float envelope = std::exp(-decay * t);

			// Samples are 16-bit, so they run from -32768 to 32767. We stay
			// well short of the ends: pushing right to the limit distorts.
			samples[i] = static_cast<std::int16_t>(shaped * envelope * 9000.f);
		}

		// One channel (mono), and a channel map to tell SFML 3 so
		return SoundBuffer(samples.data(), samples.size(), 1, SAMPLE_RATE,
			{ SoundChannel::Mono });
	}
}

SoundFX::SoundFX()
	// The buffers are declared first, so they are built first - each one
	// generated on the spot, no files involved
	: m_BlipBuffer(makeTone(760.f, 0.09f, 28.f, false))
	, m_PingBuffer(makeTone(1180.f, 0.14f, 18.f, false))
	, m_TapBuffer(makeTone(420.f, 0.06f, 34.f, false))
	, m_BuzzBuffer(makeTone(120.f, 0.40f, 6.f, true))
	// ...and only then the Sounds, each bound to a buffer already full of data
	, m_Blip(m_BlipBuffer)
	, m_Ping(m_PingBuffer)
	, m_Tap(m_TapBuffer)
	, m_Buzz(m_BuzzBuffer)
{
	// The buzz is deliberately abrasive, so take the edge off it
	m_Buzz.setVolume(70.f);
}

void SoundFX::playBatHit()
{
	m_Blip.play();
}

void SoundFX::playScore()
{
	m_Ping.play();
}

void SoundFX::playWall()
{
	m_Tap.play();
}

void SoundFX::playLifeLost()
{
	m_Buzz.play();
}
