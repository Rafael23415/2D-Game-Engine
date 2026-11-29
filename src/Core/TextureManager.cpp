#include "TextureManager.h"

#include <glad/glad.h>

#include "stb_image.h"
#include "Debug.h"

namespace Engineering2D
{
	using namespace Math;
	
	Texture::Texture(unsigned int textureIndex) : m_textureIndex(textureIndex)
	{
		Debug::Log("Created texture");
	}

	Texture::~Texture()
	{
		glDeleteTextures(1, &m_textureIndex);
		Debug::Log("Destroyed texture");
	}

	const unsigned int& Texture::GetTextureIndex() const
	{
		return m_textureIndex;
	}

	const Vector2DInt& Texture::GetFrameSize() const
	{
		return m_frameSize;
	}

	//===========================================================================

	std::shared_ptr<Texture> TextureManager::GetTexture(const char* filePath)
	{
		if (const auto it = m_textures.find(filePath); it != m_textures.end())
		{
			Debug::Log("Loaded: ", filePath);
			return it->second;
		}

		unsigned int texture;

		if (GenerateTexture(filePath, texture))
		{
			auto p_texture = std::make_shared<Texture>(texture);
			m_textures[filePath] = p_texture;

			Debug::Log("Created: ", filePath);

			return p_texture;
		}
		
		Debug::LogError("Failed getting texture!");
		
		return nullptr;
	}

	bool TextureManager::GenerateTexture(const char* filePath, unsigned int& textureIndex) const
	{
		GLuint t;
		glGenTextures(1, &t);
		glActiveTexture(GL_TEXTURE0 + static_cast<int>(m_textures.size()));
		glBindTexture(GL_TEXTURE_2D, t);
		
		// Set texture parameters
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST_MIPMAP_NEAREST);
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
			glDeleteTextures(1, &t);
			return false;
		}
		
		stbi_image_free(data);
		glBindTexture(GL_TEXTURE_2D, 0);
		
		textureIndex = t;

		return true;
	}
}
