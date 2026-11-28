#pragma once

#include <string>
#include <unordered_map>
#include <memory>

#include "Vector2D.h"
#include "Vector2DInt.h"

namespace Engineering2D
{
	class Texture
	{
	public:
		Texture(unsigned int textureIndex);
		~Texture();
		
		const unsigned int& GetTextureIndex() const;
		const Math::Vector2DInt& GetFrameSize() const;

	private:
		unsigned int m_textureIndex;

		// SDL_FRect spritePositionScale;
		// SDL_FRect spriteCrop;
		//
		// Vector2D textureSize;
		Math::Vector2DInt m_frameSize;
		//
		// const float frame_duration = 0;
		// float frameTime = 0;
	};
	
	//===========================================================================

	class TextureManager
	{
	public:
		TextureManager() = default;
		~TextureManager() = default;

		std::shared_ptr<Texture> GetTexture(const char* filePath);

	private:
		std::unordered_map<std::string, std::shared_ptr<Texture>> m_textures;

		bool GenerateTexture(const char* filePath, unsigned int& textureIndex) const;
	};
}
