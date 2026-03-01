#include "Renderer.hpp"

#include <glad/glad.h>
#include <GLFW/glfw3.h>

#include "Platform/Window/Window.hpp"

//temporarilty ambiosious
#include <array>
#include "Utils/Loader/FileLoader.hpp"
#include "Graphics/OpenGL/Shader/Shader.hpp"
#include "Graphics/OpenGL/Buffers/VertexBuffer/VertexBuffer.hpp"
#include "Graphics/OpenGL/Buffers/VertexInputLayout/VertexInputLayout.hpp"

namespace graphics::opengl
{
	static Shader shader;
	static VertexBuffer vertexBuffer;
	static VertexInputLayout vertexInputLayout;

	Renderer::Renderer(platform::Window& window)
		: m_window(window)
	{}
	bool Renderer::Initialize()
	{
		if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
		{
			std::fprintf(stderr, "Failed to initialize GLAD.\n");
			return false;
		}

		glViewport(0, 0, 1280, 720);

		std::vector<std::byte> vertBytes = utils::loader::LoadFileToByteVector("../../../../Assets/Shaders/basic.vert.glsl");
		std::vector<std::byte> fragBytes = utils::loader::LoadFileToByteVector("../../../../Assets/Shaders/basic.frag.glsl");

		if (vertBytes.empty())
		{
			std::fprintf(stderr, "Failed to load vertex shader.\n");
		} 
		if (fragBytes.empty())
		{
			std::fprintf(stderr, "Failed to load fragment shader.\n");
		}

		ShaderPipelineDescription desc;
		desc.shaderModules.push_back({
			graphics::ShaderStage::Vertex,
			std::span<const std::byte>(vertBytes.data(), vertBytes.size())
		});
		desc.shaderModules.push_back({
			graphics::ShaderStage::Fragment,
			std::span<const std::byte>(fragBytes.data(), fragBytes.size())
		});

		if (!shader.Initialize(desc))
			return false;
		
		auto vertices = std::array<float, 9>{
			// Triangle vertices (x, y)
			0.0f,  0.5f, .0f, // Top vertex
			0.5f, -0.5f, .0f, // Bottom right vertex
		   -0.5f, -0.5f, .0f // Bottom left vertex
		};

		VertexBufferDescription vertexBufferDesc{
			vertices.data(),
			3 * 3 * sizeof(float),        // 3 vertices * 3 floats
			false
		};

		VertexInputLayoutDescription layoutDesc{
			{
				{ 0, VertexAttributeFormat::F3, 0 }  // vec3 at location 0
			},
			3 * sizeof(float)                        // stride
		};

		if (!vertexInputLayout.Initialize(layoutDesc))
		{
			std::fprintf(stderr, "Failed to initialize vertex input layout.\n");
		}

		vertexBuffer.Initialize(vertexBufferDesc);
		vertexBuffer.Bind();
		vertexInputLayout.LoadBuffers(layoutDesc);
		vertexBuffer.Unbind();

		return true;
	}
	void Renderer::BeginFrame()
	{
		glClear(GL_COLOR_BUFFER_BIT);
		glClearColor(0.2f, 0.3f, 0.3f, 1.0f);

		shader.Bind();
		vertexInputLayout.Bind();
		glDrawArrays(GL_TRIANGLES, 0, 3);
	}
	void Renderer::EndFrame()
	{
		m_window.SwapBuffers();
	}
}