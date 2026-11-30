#include "TextureManager.h"

#include <glad/glad.h>

#include "stb_image.h"
#include "Debug.h"

namespace Engineering2D
{
	using namespace Math;

	Texture::Texture(unsigned int textureIndex, Math::Vector2DInt tilling) : m_textureID(textureIndex), m_tilling(tilling)
	{
		Debug::Log("Created texture of ", tilling);
	}

	Texture::~Texture()
	{
		glDeleteTextures(1, &m_textureID);
		Debug::Log("Destroyed texture");
	}

	const unsigned int& Texture::GetTextureID() const
	{
		return m_textureID;
	}

	const Vector2DInt& Texture::GetFrameSize() const
	{
		return m_frameSize;
	}

	const Math::Vector2DInt& Texture::GetTilling() const
	{
		return m_tilling;
	}

	//===========================================================================

	std::shared_ptr<Texture> TextureManager::GetTexture(const char* filePath, Vector2DInt tilling)
	{
		if (const auto it = m_textures.find(filePath); it != m_textures.end())
		{
			Debug::Log("Loaded: ", filePath);
			return it->second;
		}

		unsigned int texture;

		if (GenerateTexture(filePath, texture))
		{
			auto p_texture = std::make_shared<Texture>(texture, tilling);
			m_textures[filePath] = p_texture;

			Debug::Log("Created: ", filePath);

			return p_texture;
		}
		
		Debug::LogError("Failed getting texture!");
		
		return nullptr;
	}

	bool TextureManager::GenerateTexture(const char* filePath, unsigned int& textureID) const
	{
		GLuint textID;
		glGenTextures(1, &textID);
		glBindTexture(GL_TEXTURE_2D, textID);
		
		// Set texture parameters
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);

		stbi_set_flip_vertically_on_load(true);
		
		int width, height, nrChannels;
		unsigned char* data = stbi_load(filePath, &width, &height, &nrChannels, 0);
		if (data) {

			GLint format = nrChannels == 4 ? GL_RGBA : GL_RGB;
			
			glTexImage2D(GL_TEXTURE_2D, 0, format, width, height, 0, format, GL_UNSIGNED_BYTE, data);
			glGenerateMipmap(GL_TEXTURE_2D);
		}
		else {
			Debug::LogWarning("Failed to load texture '", filePath, "' ", stbi_failure_reason());
			glDeleteTextures(1, &textID);
			return false;
		}
		
		stbi_image_free(data);
		glBindTexture(GL_TEXTURE_2D, 0);
		
		textureID = textID;

		return true;
	}
}
