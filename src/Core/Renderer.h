#pragma once

#include <memory>
#include <string>

#include <SDL3/SDL.h>
#include <glad/glad.h>

#include "TextureManager.h"
#include "Transform.h"
#include "Vector2DInt.h"

namespace Engineering2D
{
	/**
	 * 
	 */
	class Renderer
	{
	private:
		struct Window_Impl;
		struct Context_Impl;
		
		std::unique_ptr<Window_Impl> m_window;
		std::unique_ptr<Context_Impl> m_context;
		
		struct VBO_Impl;
		struct VAO_Impl;
		struct EBO_Impl;
		struct ShaderProgram_Impl;
		
		std::unique_ptr<VBO_Impl> m_vbo;
		std::unique_ptr<VAO_Impl> m_vao;
		std::unique_ptr<EBO_Impl> m_ebo;
		std::unique_ptr<ShaderProgram_Impl> m_shaderProgram;
		
		int transLoc;
		int texLoc;
		int tilingLoc;
		int texSizeLoc;
		int frameLoc;
		
		void GetShaderSource(const std::string& path, std::string& sourceCode);
		unsigned int CompileShader(GLenum type, const std::string& shaderSource);
		unsigned int CreateShaderProgram(const std::string& vertexShaderSource, const std::string& fragmentShaderSource);
		
	public:
		Renderer(const char* title, Math::Vector2DInt windowSize);
		~Renderer();
		
		void ClearContext() const;
		void Render(const Math::Transform& transform, const Texture* texture, const int& frameToRender) const;
		void SwapWindow() const;
	};
}
