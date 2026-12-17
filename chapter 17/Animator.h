// Animator.h - steps a sprite through the frames of a sprite-sheet strip over time.
#pragma once
#include "Component.h"
#include <SFML/Graphics.hpp>

// The book's home for sprite animation. You hand it the whole strip of frames as a
// single region from the atlas, how many frames are in it, and how many frames per
// second to play. It works out one frame's width by dividing the strip's width by
// the frame count, advances a delta-time timer, and each step reaches over to the
// object's SpriteGraphics to show the next frame's rectangle.
class Animator : public Component
{
public:
	Animator(sf::IntRect strip, int frameCount, float framesPerSecond);

	void update(GameObject& object, float dt) override;

private:
	sf::IntRect m_Strip;       // the whole run of frames, from the atlas
	int m_FrameCount;
	int m_FrameWidth;          // strip width / frame count - worked out for us
	float m_SecondsPerFrame;
	float m_Elapsed = 0.f;
	int m_CurrentFrame = 0;
};
