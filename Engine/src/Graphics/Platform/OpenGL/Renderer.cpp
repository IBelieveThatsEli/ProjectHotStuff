#include "Renderer.hpp"

#include <glad/gl.h>
#include <GLFW/glfw3.h>
#include <cassert>

#include "IndexBuffer.hpp"
#include "Mesh.hpp"
#include "Shader.hpp"
#include "VertexBuffer.hpp"
#include "VertexLayout.hpp"
#include "Material.hpp"

#include "Runtime/EventBus/EventBus.hpp"

#include "Platform/Window/Window.hpp"

//temp
#include "Mesh.hpp"
#include "Material.hpp"
#include "Shader.hpp"
#include "Texture.hpp"
#include <array>
#include "Core/Utils/Loader/FileLoader.hpp"
#include "Core/Utils/Loader/ImageLoader.hpp"

namespace graphics::platform::opengl
{
	static std::unique_ptr<rhi::Shader> s_testShader = nullptr;
	static std::unique_ptr<rhi::Mesh> s_testMesh = nullptr;
	static std::unique_ptr<rhi::Material> s_testMaterial = nullptr;
	static std::unique_ptr<rhi::Texture> s_testTexture = nullptr;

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

		std::array<float, 20> vertices = {
			 0.5f,  0.5f, 0.0f, 1.0f, 1.0f,  // top right
			 0.5f, -0.5f, 0.0f, 1.0f, 0.0f,  // bottom right
			-0.5f, -0.5f, 0.0f, 0.0f, 0.0f,  // bottom left
			-0.5f,  0.5f, 0.0f, 0.0f, 1.0f   // top left 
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
			.vertexData = std::span<const std::byte>(
				reinterpret_cast<const std::byte*>(vertices.data()),
				vertices.size() * sizeof(float)
			),
			.indexData = std::span<const std::byte>(
				reinterpret_cast<const std::byte*>(indices.data()),
				indices.size() * sizeof(std::uint16_t)
			),
			.layout = {
				.attributes = {
					{ 0, rhi::VertexLayout::AttributeFormat::F3, 0 },
					{ 1, rhi::VertexLayout::AttributeFormat::F2, 3 * sizeof(float) }
				},
				.strideInBytes = 5 * sizeof(float)
			},
			.indexType = rhi::IndexBuffer::Type::UInt16,
			.topology = rhi::Mesh::PrimitiveTopology::Triangles
		});

		s_testMaterial = CreateMaterial();
		s_testMaterial->LoadShader(s_testShader.get());
		s_testMaterial->SetBaseColor(1.0f, 0.0f, 0.0f, 1.0f);

		auto texture = utils::loader::LoadImage("../../../../Assets/Images/box.jpg");
		Texture::Description textureDesc {
			.data = texture.pixels,
			.width = texture.width,
			.height = texture.height,
			.format = rhi::Texture::Format::RGBA8
		};
		s_testTexture = CreateTexture();
		s_testTexture->Initialize(textureDesc);

		s_testMaterial->SetBaseColorTexture(s_testTexture.get());
		
		utils::loader::FreeImage(texture);

		return true;
	}
	void Renderer::BeginFrame()
	{
		glClear(GL_COLOR_BUFFER_BIT);
		glClearColor(0.2f, 0.3f, 0.3f, 1.0f);

		//s_testShader->Bind()
		s_testMaterial->Bind();
		s_testMesh->Draw();
	}
	void Renderer::EndFrame()
	{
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
	std::unique_ptr<rhi::Material> Renderer::CreateMaterial()
	{
		return std::make_unique<Material>();
	}
	std::unique_ptr<rhi::Texture> Renderer::CreateTexture()
	{
		return std::make_unique<Texture>();
	}
}