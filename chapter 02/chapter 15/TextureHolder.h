#pragma once
#include <SFML/Graphics.hpp>
#include <map>
#include <string>

// A single, shared home for every texture in the game. Ask it for a texture by
// filename and it either loads it (the first time) or hands back the copy it
// already has - so we never load the same image twice.
class TextureHolder
{
private:
	// The filename -> Texture lookup table
	std::map<std::string, sf::Texture> m_Textures;

	// A pointer to the one and only TextureHolder (the "singleton")
	static TextureHolder* m_s_Instance;

public:
	TextureHolder();

	// A static function - call it as TextureHolder::GetTexture(...),
	// with no object needed.
	static sf::Texture& GetTexture(const std::string& filename);
};
