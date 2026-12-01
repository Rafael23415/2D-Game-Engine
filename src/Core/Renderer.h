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
		struct WindowImpl;
		struct ContextImpl;
		
		std::unique_ptr<WindowImpl> m_window;
		std::unique_ptr<ContextImpl> m_context;
		
		unsigned int m_vbo;
		unsigned int m_vao;
		unsigned int m_ebo;
		
		unsigned int transLoc;
		unsigned int texLoc;
		unsigned int tillingLoc;
		unsigned int texSizeLoc;
		unsigned int frameLoc;
		
		unsigned int m_shaderProgram;
		
		unsigned int GetUniformLocation(const std::string& name) const;
		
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
