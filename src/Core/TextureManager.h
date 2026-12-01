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
		Texture(unsigned int textureIndex, Math::Vector2DInt textureSize, Math::Vector2DInt tiling);
		~Texture();
		
		const unsigned int& GetTextureID() const;
		const Math::Vector2DInt& GetTextureSize() const;
		const Math::Vector2DInt& GetFrameSize() const;
		const Math::Vector2DInt& GetTiling() const;

	private:
		unsigned int m_textureID;

		// SDL_FRect spritePositionScale;
		// SDL_FRect spriteCrop;
		//
		Math::Vector2DInt m_textureSize;
		Math::Vector2DInt m_frameSize;
		Math::Vector2DInt m_tiling;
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

		std::shared_ptr<Texture> GetTexture(const char* filePath, Math::Vector2DInt tilling);

	private:
		std::unordered_map<std::string, std::shared_ptr<Texture>> m_textures;

		bool GenerateTexture(const char* filePath, unsigned int& textureID, Math::Vector2DInt& textureSize) const;
	};
}
