#include "Renderer.h"

#include <SDL3/SDL.h>
#include <glad/glad.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <stdexcept>
#include <fstream>
#include <filesystem>

#include "Debug.h"
#include "Transform.h"

namespace Engineering2D
{
	using namespace Math;
	
#pragma region PIMPL
	
	// ---------------------------------------------------------
	// Window implementation
	// ---------------------------------------------------------

	struct Renderer2D::Window_Impl
	{
		std::unique_ptr<SDL_Window, decltype(&SDL_DestroyWindow)> m_windowPtr;

		Window_Impl(const char* title, const Vector2DInt windowSize) : m_windowPtr(SDL_CreateWindow(title, windowSize.x, windowSize.y, SDL_WINDOW_OPENGL), SDL_DestroyWindow)
		{
			if (!m_windowPtr)
			{
				throw std::runtime_error(std::string("Failed to create SDL Window: ") + SDL_GetError());
			}

			Debug::Log("Created window: ", title, " | ", windowSize);
		}

		~Window_Impl()
		{
			Debug::Log("Destroyed window");
		}

		void SwapWindow() const
		{
			SDL_GL_SwapWindow(m_windowPtr.get());
		}
	};

	// ---------------------------------------------------------
	// Context implementation
	// ---------------------------------------------------------

	struct Renderer2D::Context_Impl
	{
		std::unique_ptr<SDL_GLContext> m_contextPtr = nullptr;

		Context_Impl(const Window_Impl& window)
		{
			m_contextPtr = std::make_unique<SDL_GLContext>(SDL_GL_CreateContext(window.m_windowPtr.get()));

			if (!m_contextPtr)
			{
				throw std::runtime_error(std::string("Failed to create OpenGL context: ") + SDL_GetError());
			}

			Debug::Log("Created context");
		}
		
		~Context_Impl()
		{
			SDL_GL_DestroyContext(*m_contextPtr);
			Debug::Log("Destroyed context");
		}
	};

	// ---------------------------------------------------------
	// VBO implementation
	// ---------------------------------------------------------
	
	class Renderer2D::VBO_Impl
	{
	public:
		VBO_Impl(const int amount, const float vertices[])
		{
			// GPU Buffer
			glGenBuffers(1, &m_vboImpl);
			
			glBindBuffer(GL_ARRAY_BUFFER, m_vboImpl);
			
			if (auto error = glGetError())
			{
				throw std::runtime_error(std::string("Failed to create VBO: ") + std::to_string(error));
			}
			
			glBufferData(GL_ARRAY_BUFFER, sizeof(float) * amount, vertices, GL_STATIC_DRAW);
		}
		
		~VBO_Impl()
		{
			glDeleteBuffers(1, &m_vboImpl);
		}
		
	private:
		unsigned int m_vboImpl = 0;
	};
	
	// ---------------------------------------------------------
	// VAO implementation
	// ---------------------------------------------------------
	
	class Renderer2D::VAO_Impl
	{
	public:
		VAO_Impl()
		{
			// Vertex attributes
			glGenVertexArrays(1, &m_vaoImpl);
			
			if (auto error = glGetError())
			{
				throw std::runtime_error(std::string("Failed to create VAO: ") + std::to_string(error));
			}
		}
		
		~VAO_Impl()
		{
			glDeleteVertexArrays(1, &m_vaoImpl);
		}
		
		void Bind() const
		{
			glBindVertexArray(m_vaoImpl);
		}
		
		void Unbind() const
		{
			glBindVertexArray(0);
		}
		
		void VertexAttributePointer(const int index, const int size, const int stride, const int offset)
		{
			glEnableVertexAttribArray(index);
			glVertexAttribPointer(index, size, GL_FLOAT, GL_FALSE,
				stride, (void*)(offset * sizeof(float)));
		}
		
	private:
		unsigned int m_vaoImpl = 0;
	};
	
	// ---------------------------------------------------------
	// EBO implementation
	// ---------------------------------------------------------

	class Renderer2D::EBO_Impl
	{
	public:
		EBO_Impl(const int amount, const unsigned int indices[])
		{
			// Index Buffer
			glGenBuffers(1, &m_eboImpl);

			if (auto error = glGetError())
			{
				throw std::runtime_error(std::string("Failed to create EBO: ") + std::to_string(error));
			}
			
			glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, m_eboImpl);
			glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(float) * amount, indices, GL_STATIC_DRAW);
		}
		
		~EBO_Impl()
		{
			glDeleteBuffers(1, &m_eboImpl);
		}
		
	private:
		unsigned int m_eboImpl = 0;
	};
	
	// ---------------------------------------------------------
	// Shader Program implementation
	// ---------------------------------------------------------
	
	class Renderer2D::ShaderProgram_Impl
	{
	public:
		ShaderProgram_Impl()
		{
			std::string vertexShaderSource;
			std::string fragmentShaderSource;
			
			GetShaderSource("src/Shaders/Vertex.shader", vertexShaderSource);
			GetShaderSource("src/Shaders/Fragment.shader", fragmentShaderSource);
			
			CreateShaderProgram(vertexShaderSource, fragmentShaderSource);
			
			if (auto error = glGetError())
			{
				throw std::runtime_error(std::string("Failed to create Shader Program: ") + std::to_string(error));
			}
		}
		
		~ShaderProgram_Impl()
		{
			glDeleteProgram(m_shaderProgramImpl);
		}
		
		void UseProgram() const
		{
			glUseProgram(m_shaderProgramImpl);
		}
		
		int GetUniformLocation(const std::string& name) const
		{
			int location = glGetUniformLocation(m_shaderProgramImpl, name.c_str());
			
			if (location < 0)
			{
				Debug::LogError("SHADERS: Uniform location '", name, "' not found");
			}
			
			return location;
		}
		
	private:
		unsigned int m_shaderProgramImpl = 0;
		
		void GetShaderSource(const std::string& path, std::string& sourceCode)
		{
			std::ifstream file(path.c_str());

			if (file.is_open())
			{
				std::string line;
				while (std::getline(file, line))
				{
					sourceCode += line + "\n";
				}
				file.close();
			}
		}
		
		unsigned int CompileShader(GLenum type, const std::string& shaderSource)
		{
			GLuint shader = glCreateShader(type);
			const char* source = shaderSource.c_str();
			glShaderSource(shader, 1, &source, NULL);
			glCompileShader(shader);

			GLint success;
			char infoLog[512];
		
			glGetShaderiv(shader, GL_COMPILE_STATUS, &success);
			if (!success)
			{
				glGetShaderInfoLog(shader, 512, NULL, infoLog);
				Debug::LogError("ERROR::SHADER::", (type == GL_VERTEX_SHADER ? "VERTEX" : "FRAGMENT"), "::COMPILATION_FAILED\n", infoLog);
				glDeleteShader(shader);
				return 0;
			}

			return shader;
		}

		void CreateShaderProgram(const std::string& vertexShaderSource, const std::string& fragmentShaderSource)
		{
			/*
			 * Shader called for every vertex.
			 * Tells OpenGL where the vertex will be, it's color and the texture coordinates.
			 */
			GLuint vertexShader = CompileShader(GL_VERTEX_SHADER, vertexShaderSource);
		
			/*
			 * Called for each pixel that's inside the triangle, filling it.
			 * Decides the color of the pixel.
			 */
			GLuint fragmentShader = CompileShader(GL_FRAGMENT_SHADER, fragmentShaderSource);
		
			if (!vertexShader || !fragmentShader)
			{
				glDeleteShader(vertexShader);
				glDeleteShader(fragmentShader);
				
				throw std::runtime_error("Failed creating shaders!");
			}

			// Create program
			m_shaderProgramImpl = glCreateProgram();
			
			// Attach shaders and link
			glAttachShader(m_shaderProgramImpl, vertexShader);
			glAttachShader(m_shaderProgramImpl, fragmentShader);
			glLinkProgram(m_shaderProgramImpl);
			
			// Clean up individual shaders
			glDeleteShader(vertexShader);
			glDeleteShader(fragmentShader);

			GLint success;
			char infoLog[512];

			glGetProgramiv(m_shaderProgramImpl, GL_LINK_STATUS, &success);
			if (!success) {
				glGetProgramInfoLog(m_shaderProgramImpl, 512, NULL, infoLog);
				glDeleteProgram(m_shaderProgramImpl);
				
				throw std::runtime_error(std::string("ERROR::SHADER::PROGRAM::LINKING_FAILED\n") + infoLog);
			}
		}
	};
	
#pragma endregion
	
	// ---------------------------------------------------------
	// Renderer
	// ---------------------------------------------------------

	Renderer2D::Renderer2D(const char* title, Vector2DInt windowSize)
	{
		if (!SDL_Init(SDL_INIT_VIDEO)) {
			throw std::runtime_error(std::string("SDL_Init failed: ") + SDL_GetError());
		}
		
		SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, SDL_GL_CONTEXT_PROFILE_CORE);
		SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 3);
		SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 3);
		SDL_GL_SetAttribute(SDL_GL_STENCIL_SIZE, 8);

		int profileMask;
		int majorVersion;
		int minorVersion;
		
		SDL_GL_GetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, &profileMask);
		SDL_GL_GetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, &majorVersion);
		SDL_GL_GetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, &minorVersion);
		
		Debug::Log(profileMask == 1 ? "OpenGL Core Profile" : (profileMask == 2 ? "OpenGL Compatibility Profile" : "GLX_CONTEXT_ES2_PROFILE_BIT_EXT"), " | Version ", majorVersion, ".", minorVersion);

		m_window = std::make_unique<Window_Impl>(title, windowSize);
		if (!m_window) {
			SDL_Quit();
		}

		m_context = std::make_unique<Context_Impl>(*m_window);
		if (!m_context) {
			m_window.reset();
			SDL_Quit();
		}

		if (!gladLoadGLLoader((GLADloadproc)SDL_GL_GetProcAddress)) {
			m_context.reset();
			m_window.reset();
			SDL_Quit();
			throw std::runtime_error(std::string("Failed to initialize GLAD"));
		}

		int vertexAmount = 4;
		int vertexPositionSize = 2;
		int vertexTextureCoordsSize = 2;

		// CPU Buffer
		float vertices[] = {
			// positions // texture coords
			0.5f,  0.5f, 1.0f, 1.0f,  // top right
			0.5f, -0.5f, 1.0f, 0.0f,  // bottom right
		   -0.5f, -0.5f, 0.0f, 0.0f,  // bottom left
		   -0.5f,  0.5f, 0.0f, 1.0f   // top left
		};
		unsigned int indices[] = {
			0, 1, 3,   // first triangle
			1, 2, 3    // second triangle
		};
		
		m_vao = std::make_unique<VAO_Impl>();
		
		// Bind VAO
		m_vao->Bind();
		
		m_vbo = std::make_unique<VBO_Impl>(20, vertices);
		m_ebo = std::make_unique<EBO_Impl>(6, indices);
		m_shaderProgram = std::make_unique<ShaderProgram_Impl>();
		
		m_shaderProgram->UseProgram();
		
		m_vao->VertexAttributePointer(0, vertexPositionSize, sizeof(vertices) / vertexAmount, 0);
		m_vao->VertexAttributePointer(1, vertexTextureCoordsSize, sizeof(vertices) / vertexAmount, vertexPositionSize);
		
		texOffsetLoc = m_shaderProgram->GetUniformLocation("textureOffset");
		frameSizeLoc = m_shaderProgram->GetUniformLocation("frameSize");
		transLoc = m_shaderProgram->GetUniformLocation("transform");
		texLoc = m_shaderProgram->GetUniformLocation("m_texture");
		
		// Unbind VAO
		m_vao->Unbind();
	}
	
	Renderer2D::~Renderer2D()
	{
		m_vao.reset();
		m_vbo.reset();
		m_ebo.reset();
		m_shaderProgram.reset();
		m_context.reset();
		m_window.reset();
		
		Debug::Log("Quit Application");
		
		SDL_Quit();
	}

	void Renderer2D::ClearContext() const
	{
		glClearColor(0.2f, 0.3f, 0.3f, 1.0f);
		glClear(GL_COLOR_BUFFER_BIT);
	}
	
	void Renderer2D::Render(const Transform& transform, const Texture* texture, const int& frameToRender) const
	{
		if (auto error = glGetError())
		{
			Debug::LogError("Failed something: ", error);
		}
		
		Vector2DInt windowSize;
		SDL_GetWindowSize(SDL_GL_GetCurrentWindow(), &windowSize.x, &windowSize.y);
		
		auto vertexTransform = glm::mat4(1.0f);
		
		vertexTransform = glm::ortho(-(windowSize.x / 2.0f), windowSize.x / 2.0f, -(windowSize.y / 2.0f), windowSize.y / 2.0f);
		vertexTransform = glm::translate(vertexTransform, glm::vec3(transform.position.x, transform.position.y, 1.0f));
		vertexTransform = glm::rotate(vertexTransform, glm::radians(transform.rotation), glm::vec3(0.0f, 0.0f, 1.0f));
		vertexTransform = glm::scale(vertexTransform, glm::vec3(transform.scale.x * texture->GetFrameSize().x, transform.scale.y * texture->GetFrameSize().y, 1.0f));
		
		Vector2D tiling { static_cast<float>(texture->GetTiling().x), static_cast<float>(texture->GetTiling().y) };
		Vector2D frameSize = 1.0f / tiling;
		
		int cols = texture->GetTiling().x;
		float column = static_cast<float>(frameToRender % cols);
		float row = static_cast<float>(frameToRender / cols);
		
		Vector2D textureOffset { frameSize.x * column, 1 - frameSize.y * (row + 1) };
		
		glUniform2f(texOffsetLoc, textureOffset.x, textureOffset.y);
		glUniform2f(frameSizeLoc, frameSize.x, frameSize.y);
		glUniformMatrix4fv(transLoc, 1, GL_FALSE, glm::value_ptr(vertexTransform));
		
		glActiveTexture(GL_TEXTURE0);
		glBindTexture(GL_TEXTURE_2D, texture->GetTextureID());
		
		m_vao->Bind();
		glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, nullptr);
		m_vao->Unbind();
	}
	
	void Renderer2D::SwapWindow() const
	{
		if(m_window)
		{
			m_window->SwapWindow();
		}
	}
}
