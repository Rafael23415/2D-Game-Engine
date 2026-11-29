#include "Graphics.h"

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

	// ---------------------------------------------------------
	// Window implementation
	// ---------------------------------------------------------

	struct Graphics::WindowImpl
	{
		std::unique_ptr<SDL_Window, decltype(&SDL_DestroyWindow)> m_windowPtr;

		WindowImpl(const char* title, const Vector2DInt windowSize) : m_windowPtr(SDL_CreateWindow(title, windowSize.x, windowSize.y, SDL_WINDOW_OPENGL), SDL_DestroyWindow)
		{
			if (!m_windowPtr)
			{
				throw std::runtime_error(std::string("Failed to create SDL Window: ") + SDL_GetError());
			}

			Debug::Log("Created window: ", title, " | ", windowSize);
		};

		void SwapWindow()
		{
			SDL_GL_SwapWindow(m_windowPtr.get());
		};
	};

	// ---------------------------------------------------------
	// OpenGL context implementation
	// ---------------------------------------------------------

	struct Graphics::ContextImpl
	{
		SDL_GLContext m_contextPtr = nullptr;

		ContextImpl(const WindowImpl& window)
		{
			m_contextPtr = SDL_GL_CreateContext(window.m_windowPtr.get());

			if (!m_contextPtr)
			{
				throw std::runtime_error(std::string("Failed to create OpenGL context: ") + SDL_GetError());
			}

			Debug::Log("Created context");
		}
		
		~ContextImpl()
		{
			SDL_GL_DestroyContext(m_contextPtr);
		}
	};

	// ---------------------------------------------------------
	// Graphics
	// ---------------------------------------------------------

	void Graphics::GetShaderSource(const std::string& path, std::string& sourceCode)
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

	unsigned int Graphics::CompileShader(GLenum type, const std::string& shaderSource)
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

	unsigned int Graphics::CreateShaderProgram(const std::string& vertexShaderSource, const std::string& fragmentShaderSource)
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
			Debug::LogError("Failed creating shaders!");

			glDeleteShader(vertexShader);
			glDeleteShader(fragmentShader);
			return 0;
		}

		// Create program
		GLuint shaderProgram = glCreateProgram();

		// Attach shaders and link
		glAttachShader(shaderProgram, vertexShader);
		glAttachShader(shaderProgram, fragmentShader);
		glLinkProgram(shaderProgram);

		// Clean up individual shaders
		glDeleteShader(vertexShader);
		glDeleteShader(fragmentShader);

		GLint success;
		char infoLog[512];

		glGetProgramiv(shaderProgram, GL_LINK_STATUS, &success);
		if (!success) {
			glGetProgramInfoLog(shaderProgram, 512, NULL, infoLog);
			Debug::LogError("ERROR::SHADER::PROGRAM::LINKING_FAILED\n", infoLog);
			glDeleteProgram(shaderProgram);

			return 0;
		}

		return shaderProgram;
	}

	Graphics::Graphics(const char* title, Vector2DInt windowSize)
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
		
		Debug::Log((profileMask == 1 ? "OpenGL Core Profile" : (profileMask == 2 ? "OpenGL Compatibility Profile" : "GLX_CONTEXT_ES2_PROFILE_BIT_EXT")), " | Version ", majorVersion, ".", minorVersion);

		m_window = std::make_unique<WindowImpl>(title, windowSize);
		if (!m_window.get()) {
			SDL_Quit();
			throw std::runtime_error(std::string("Failed to create SDL Window: ") + SDL_GetError());
		}

		m_context = std::make_unique<ContextImpl>(*m_window);
		if (!m_context) {
			m_window.reset();
			SDL_Quit();
			throw std::runtime_error(std::string("Failed to create OpenGL context: ") + SDL_GetError());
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

		// Vertex attributes
		glGenVertexArrays(1, &m_vao);
		glBindVertexArray(m_vao);

		// GPU Buffer
		glGenBuffers(1, &m_vbo);

		glBindBuffer(GL_ARRAY_BUFFER, m_vbo);
		glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

		// Index Buffer
		glGenBuffers(1, &m_ebo);

		glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, m_ebo);
		glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices), indices, GL_STATIC_DRAW);

		std::string vertexShaderSource;
		std::string fragmentShaderSource;

		GetShaderSource("src/Shaders/Vertex.shader", vertexShaderSource);
		GetShaderSource("src/Shaders/Fragment.shader", fragmentShaderSource);

		m_shaderProgram = CreateShaderProgram(vertexShaderSource, fragmentShaderSource);

		if (!m_shaderProgram)
		{
			throw std::runtime_error("Failed creating program!");
		}
		
		glUseProgram(m_shaderProgram);
		
		GLuint posAttrib = glGetAttribLocation(m_shaderProgram, "position");
		glEnableVertexAttribArray(posAttrib);
		glVertexAttribPointer(posAttrib, vertexPositionSize, GL_FLOAT, GL_FALSE,
			sizeof(vertices) / vertexAmount, 0);
		
		GLuint texAttrib = glGetAttribLocation(m_shaderProgram, "texCoord");
		glEnableVertexAttribArray(texAttrib);
		glVertexAttribPointer(texAttrib, vertexTextureCoordsSize, GL_FLOAT, GL_FALSE,
			sizeof(vertices) / vertexAmount, (void*)(vertexPositionSize * sizeof(float)));
		
		transLoc = glGetUniformLocation(m_shaderProgram, "transform");
		texLoc = glGetUniformLocation(m_shaderProgram, "m_texture");
		
		// Unbind VAO
		glBindVertexArray(0);
	}
	
	Graphics::~Graphics()
	{
		glDeleteBuffers(1, &m_vbo);
		glDeleteVertexArrays(1, &m_vao);
		glDeleteBuffers(1, &m_ebo);
		glDeleteProgram(m_shaderProgram);
		
		if (m_context)
		{
			m_context.reset();
			Debug::Log("Destroyed Context");
		}
		
		if (m_window)
		{
			m_window.reset();
			Debug::Log("Destroyed Window");
		}
		
		Debug::Log("Quit Application");
		
		SDL_Quit();

		// 1 m = 32 pixels
	}

	void Graphics::ClearContext() const
	{
		glClearColor(0.2f, 0.3f, 0.3f, 1.0f);
		glClear(GL_COLOR_BUFFER_BIT);
	}
	
	void Graphics::Render(const Transform& transform, const Texture* texture) const
	{
		Vector2DInt windowSize;
		SDL_GetWindowSize(SDL_GL_GetCurrentWindow(), &windowSize.x, &windowSize.y);
		
		auto vertexTransform = glm::mat4(1.0f);
		
		vertexTransform = glm::ortho(-(windowSize.x / 2.0f), windowSize.x / 2.0f, -(windowSize.y / 2.0f), windowSize.y / 2.0f);
		vertexTransform = glm::translate(vertexTransform, glm::vec3(transform.position.x, transform.position.y, 1.0f));
		vertexTransform = glm::rotate(vertexTransform, glm::radians(transform.rotation), glm::vec3(0.0f, 0.0f, 1.0f));
		vertexTransform = glm::scale(vertexTransform, glm::vec3(transform.scale.x * 64, transform.scale.y * 64, 0));
		
		glUniformMatrix4fv(transLoc, 1, GL_FALSE, glm::value_ptr(vertexTransform));
		
		glUniform1i(texLoc, texture->GetTextureIndex());
		glBindTexture(GL_TEXTURE_2D, texture->GetTextureIndex());
		
		glBindVertexArray(m_vao);
		glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, nullptr);
		glBindVertexArray(0);
	}
	
	void Graphics::SwapWindow() const
	{
		if(m_window)
		{
			m_window->SwapWindow();
		}
	}
}
