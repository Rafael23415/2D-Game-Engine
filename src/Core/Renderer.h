#pragma once

#include <memory>

#include "TextureManager.h"
#include "Transform.h"
#include "Vector2DInt.h"

namespace Engineering2D
{
	class VBO
	{
	public:
		VBO(const int amount, const float vertices[]);
		~VBO();

	private:
		unsigned int m_vbo = 0;
	};

	class VAO
	{
	public:
		VAO();
		~VAO();

		void Bind() const;
		void Unbind() const;

		void VertexAttributePointer(const int index, const int size, const int stride, const int offset);

	private:
		unsigned int m_vao = 0;
	};

	enum ShaderType
	{
		Vertex_Shader,
		Fragment_Shader
	};

	class EBO
	{
	public:
		EBO(const int amount, const unsigned int indices[]);
		~EBO();

	private:
		unsigned int m_ebo = 0;
	};

	class ShaderProgram
	{
	public:
		ShaderProgram();
		~ShaderProgram();
		
		void UseProgram() const;
		int GetUniformLocation(const std::string& name) const;

	private:
		unsigned int m_shaderProgram = 0;

		void GetShaderSource(const std::string& path, std::string& sourceCode);
		unsigned int CompileShader(ShaderType type, const std::string& shaderSource);
		void CreateShaderProgram(const std::string& vertexShaderSource, const std::string& fragmentShaderSource);
	};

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
		
		std::unique_ptr<VBO> m_vbo;
		std::unique_ptr<VAO> m_vao;
		std::unique_ptr<EBO> m_ebo;
		std::unique_ptr<ShaderProgram> m_shaderProgram;
		
		int texOffsetLoc;
		int frameSizeLoc;
		int transLoc;
		int texLoc;
	};
}
