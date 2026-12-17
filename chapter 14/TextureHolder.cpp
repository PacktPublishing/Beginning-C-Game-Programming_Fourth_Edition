#include "TextureHolder.h"
#include <cassert>

using namespace sf;

// The one static instance pointer. It starts life pointing at nothing.
TextureHolder* TextureHolder::m_s_Instance = nullptr;

TextureHolder::TextureHolder()
{
	// There must only ever be ONE TextureHolder. assert() checks that belief
	// during development: if we accidentally make a second one, the program
	// stops here and tells us.
	assert(m_s_Instance == nullptr);

	// Point the static instance at this object
	m_s_Instance = this;
}

Texture& TextureHolder::GetTexture(const std::string& filename)
{
	// A shorthand reference to the map inside the one instance
	auto& textures = m_s_Instance->m_Textures;

	// Is this texture already loaded?
	auto found = textures.find(filename);
	if (found != textures.end())
	{
		// Yes - hand back the copy we already have
		return found->second;
	}

	// No - create a new entry, load the file into it, and return it
	auto& texture = textures[filename];
	if (!texture.loadFromFile(filename))
	{
		// Loading failed - the filename is probably wrong
	}
	return texture;
}
