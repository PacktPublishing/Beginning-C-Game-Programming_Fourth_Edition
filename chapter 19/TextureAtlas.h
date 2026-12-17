// TextureAtlas.h - one texture, many named regions, loaded from a data file.
#pragma once
#include <SFML/Graphics.hpp>
#include <string>
#include <unordered_map>

// A texture atlas packs many little images into one big texture. This class owns
// that texture and a table mapping a NAME ("player_run", "platform") to the
// rectangle of the texture where that image lives. Ask it for a region by name and
// it hands back the coordinates - so the rest of the game never deals in magic
// numbers, and the layout lives in a text file you can edit without recompiling.
class TextureAtlas
{
public:
	// Load the shared texture, then read the named regions from a data file.
	void load(const std::string& textureFile, const std::string& regionsFile);

	const sf::Texture& texture() const { return m_Texture; }

	// Look up a region by name. Throws if the name isn't in the atlas - a loud,
	// immediate failure beats a silent wrong rectangle.
	sf::IntRect region(const std::string& name) const;

private:
	sf::Texture m_Texture;

	// An unordered_map is a HASH table: it finds an entry by its name almost
	// instantly, without keeping the names sorted (which we don't care about here).
	std::unordered_map<std::string, sf::IntRect> m_Regions;
};
