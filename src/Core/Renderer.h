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
		virtual ~Renderer() = default;
		
		virtual void ClearContext() const = 0;
		virtual void Render(const Math::Transform& transform, const Texture* texture, const int& frameToRender) const = 0;
		virtual void SwapWindow() const = 0;
	};
	
	/**
	 * 
	 */
	class Renderer2D : public Renderer
	{
	public:
		Renderer2D(const char* title, Math::Vector2DInt windowSize);
		~Renderer2D() override;
		
		void ClearContext() const override;
		void Render(const Math::Transform& transform, const Texture* texture, const int& frameToRender) const override;
		void SwapWindow() const override;
		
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
		
		int texOffsetLoc;
		int frameSizeLoc;
		int transLoc;
		int texLoc;
	};
}
