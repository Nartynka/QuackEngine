#pragma once

#include <string>

namespace Quack
{
	class Texture
	{
	public:
		Texture(unsigned int id, std::string type, std::string path);

		unsigned int id;
		std::string type; // @TODO: in future maybe change it to enum or something
		std::string path;

		static unsigned int LoadFromFile(const char* path);
	};
}