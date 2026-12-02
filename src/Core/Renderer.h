#pragma once

#include <memory>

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
	public:
		Renderer(const char* title, Math::Vector2DInt windowSize);
		~Renderer();
		
		void ClearContext() const;
		void Render(const Math::Transform& transform, const Texture* texture, const int& frameToRender) const;
		void SwapWindow() const;
		
	private:
		struct Window_Impl;
		struct Context_Impl;
		
		std::unique_ptr<Window_Impl> m_window;
		std::unique_ptr<Context_Impl> m_context;
		
		class VBO_Impl;
		class VAO_Impl;
		class EBO_Impl;
		class ShaderProgram_Impl;
		
		std::unique_ptr<VBO_Impl> m_vbo;
		std::unique_ptr<VAO_Impl> m_vao;
		std::unique_ptr<EBO_Impl> m_ebo;
		std::unique_ptr<ShaderProgram_Impl> m_shaderProgram;
		
		int transLoc;
		int texLoc;
		int tilingLoc;
		int texSizeLoc;
		int frameLoc;
	};
}
