#include "Renderer.hpp"

#include <glad/gl.h>
#include <GLFW/glfw3.h>
#include <cassert>

#include "IndexBuffer.hpp"
#include "Mesh.hpp"
#include "Shader.hpp"
#include "VertexBuffer.hpp"
#include "VertexLayout.hpp"

#include "Runtime/EventBus/EventBus.hpp"

#include "Platform/Window/Window.hpp"

//temp
#include "Mesh.hpp"
#include "Shader.hpp"
#include <array>
#include "Core/Utils/Loader/FileLoader.hpp"

namespace graphics::platform::opengl
{
	static std::unique_ptr<rhi::Shader> s_testShader = nullptr;
	static std::unique_ptr<rhi::Mesh> s_testMesh = nullptr;

	Renderer::~Renderer()
	{

	}
	bool Renderer::Initialize(::platform::Window* window)
	{
		m_window = window;

		if (!gladLoadGL(glfwGetProcAddress))
		{
			std::fprintf(stderr, "Failed to initialize GLAD.\n");
			return false;
		}

		runtime::EventBus::Get().
			Register<runtime::FramebufferCallback>([](std::int32_t width, std::int32_t height)
				{
					glViewport(0, 0, width, height);
				});

		std::array<float, 12> vertices = {
		 0.5f,  0.5f, 0.0f,  // top right
		 0.5f, -0.5f, 0.0f,  // bottom right
		-0.5f, -0.5f, 0.0f,  // bottom left
		-0.5f,  0.5f, 0.0f   // top left 
		};

		std::array<std::uint16_t, 6> indices = {
			0, 1, 3,
			1, 2, 3
		};

		auto vertexShaderSource = utils::loader::LoadFileToByteVector("../../../../Assets/Shaders/basic.vert.glsl");
		auto fragmentShaderSource = utils::loader::LoadFileToByteVector("../../../../Assets/Shaders/basic.frag.glsl");

		s_testShader = CreateShader();

		s_testShader->Initialize({
			{
				{ rhi::ShaderStage::Vertex, std::vector<std::byte>(std::begin(vertexShaderSource), std::end(vertexShaderSource)) },
				{ rhi::ShaderStage::Fragment, std::vector<std::byte>(std::begin(fragmentShaderSource), std::end(fragmentShaderSource)) }
			}
			});

		s_testMesh = CreateMesh();
		s_testMesh->Initialize({
			std::span<const std::byte>(reinterpret_cast<const std::byte*>(vertices.data()), vertices.size() * sizeof(float)),
			std::span<const std::byte>(reinterpret_cast<const std::byte*>(indices.data()), indices.size() * sizeof(std::uint16_t)),
			3 * sizeof(float),
			rhi::Mesh::PrimitiveTopology::Triangles
			});	

		return true;
	}
	void Renderer::BeginFrame()
	{
		glClear(GL_COLOR_BUFFER_BIT);
		glClearColor(0.2f, 0.3f, 0.3f, 1.0f);

		s_testShader->Bind();
		s_testMesh->Draw();
	}
	void Renderer::EndFrame()
	{
		assert(m_window && "Window must be loaded before calling EndFrame.");
		m_window->SwapBuffers();
	}
	std::unique_ptr<rhi::Mesh> Renderer::CreateMesh()
	{
		return std::make_unique<Mesh>(this);
	}
	std::unique_ptr<rhi::Shader> Renderer::CreateShader()
	{
		return std::make_unique<Shader>();
	}
	std::unique_ptr<rhi::VertexBuffer> Renderer::CreateVertexBuffer()
	{
		return std::make_unique<VertexBuffer>();
	}
	std::unique_ptr<rhi::IndexBuffer> Renderer::CreateIndexBuffer()
	{
		return std::make_unique<IndexBuffer>();
	}
	std::unique_ptr<rhi::VertexLayout> Renderer::CreateVertexLayout()
	{
		return std::make_unique<VertexLayout>();
	}
}