// TextureAtlas.cpp
#include "TextureAtlas.h"
#include <fstream>
#include <sstream>
#include <stdexcept>

void TextureAtlas::load(const std::string& textureFile, const std::string& regionsFile)
{
	if (!m_Texture.loadFromFile(textureFile))
	{
		throw std::runtime_error("TextureAtlas: could not load texture " + textureFile);
	}

	std::ifstream file(regionsFile);
	if (!file)
	{
		throw std::runtime_error("TextureAtlas: could not open regions file " + regionsFile);
	}

	// Read the file one line at a time, skipping blanks and # comments, and pull
	// five fields off each real line: a name and four numbers.
	std::string line;
	while (std::getline(file, line))
	{
		if (line.empty() || line[0] == '#')
		{
			continue;
		}

		std::istringstream in(line);   // treat the line as a little stream to read from
		std::string name;
		int left = 0, top = 0, width = 0, height = 0;
		if (in >> name >> left >> top >> width >> height)
		{
			m_Regions[name] = sf::IntRect({ left, top }, { width, height });
		}
	}
}

sf::IntRect TextureAtlas::region(const std::string& name) const
{
	auto it = m_Regions.find(name);
	if (it == m_Regions.end())
	{
		throw std::runtime_error("TextureAtlas: no region named " + name);
	}
	return it->second;
}
