// Animator.cpp
#include "Animator.h"
#include "GameObject.h"
#include "SpriteGraphics.h"

Animator::Animator(sf::IntRect strip, int frameCount, float framesPerSecond)
	: m_Strip(strip)
	, m_FrameCount(frameCount)
	, m_FrameWidth(strip.size.x / frameCount)     // the frames share the strip equally
	, m_SecondsPerFrame(1.f / framesPerSecond)    // e.g. 12 fps -> 1/12 s per frame
{
}

void Animator::update(GameObject& object, float dt)
{
	// Bank this frame's time. When we've banked at least one frame's worth, advance -
	// a 'while' (not an 'if') so a big dt can skip several frames and stay in step.
	m_Elapsed += dt;
	while (m_Elapsed >= m_SecondsPerFrame)
	{
		m_Elapsed -= m_SecondsPerFrame;
		m_CurrentFrame = (m_CurrentFrame + 1) % m_FrameCount;   // wrap: ...4,5,0,1...
	}

	// Frame-math: frame N sits N widths into the strip. Point the sprite at that
	// slice, keeping the strip's own top and height.
	SpriteGraphics* graphics = object.getComponent<SpriteGraphics>();
	if (graphics != nullptr)
	{
		int left = m_Strip.position.x + m_CurrentFrame * m_FrameWidth;
		graphics->sprite().setTextureRect(
			sf::IntRect({ left, m_Strip.position.y }, { m_FrameWidth, m_Strip.size.y }));
	}
}
