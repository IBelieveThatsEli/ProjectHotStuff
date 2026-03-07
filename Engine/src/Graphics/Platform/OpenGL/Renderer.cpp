#include "Renderer.hpp"

#include <glad/gl.h>
#include <GLFW/glfw3.h>
#include <cassert>

#include "Buffers/IndexBuffer.hpp"
#include "Buffers/VertexBuffer.hpp"
#include "Resources/Mesh.hpp"
#include "Resources/Material.hpp"
#include "Resources/Texture.hpp"
#include "Pipeline/Shader.hpp"
#include "Pipeline/VertexLayout.hpp"

#include "Runtime/EventBus/EventBus.hpp"

#include "Platform/Window/Window.hpp"

//temp
#include "Graphics/RHI/Managers/ResourceManager.hpp"
#include "Graphics/SceneRenderer/SceneRenderer.hpp"
#include "Scene/Scene.hpp"
#include "Scene/Component/Mesh.hpp"
#include "Scene/Component/Transform.hpp"
#include <array>
#include "Core/Utils/Loader/FileLoader.hpp"
#include "Core/Utils/Loader/ImageLoader.hpp"

namespace graphics::platform::opengl
{
	static std::unique_ptr<rhi::ResourceManager> s_testResourceManager = nullptr;
	static std::unique_ptr<SceneRenderer> s_testSceneRenderer = nullptr;
	static std::unique_ptr<scene::Scene> s_testScene = nullptr;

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

		glEnable(GL_DEPTH_TEST);

		runtime::EventBus::Get().
			Register<runtime::FramebufferCallback>([](std::int32_t width, std::int32_t height)
				{
					glViewport(0, 0, width, height);
				});

		std::array vertices = {
			-0.5f, -0.5f, -0.5f,  0.0f, 0.0f,
			 0.5f, -0.5f, -0.5f,  1.0f, 0.0f,
			 0.5f,  0.5f, -0.5f,  1.0f, 1.0f,
			 0.5f,  0.5f, -0.5f,  1.0f, 1.0f,
			-0.5f,  0.5f, -0.5f,  0.0f, 1.0f,
			-0.5f, -0.5f, -0.5f,  0.0f, 0.0f,

			-0.5f, -0.5f,  0.5f,  0.0f, 0.0f,
			 0.5f, -0.5f,  0.5f,  1.0f, 0.0f,
			 0.5f,  0.5f,  0.5f,  1.0f, 1.0f,
			 0.5f,  0.5f,  0.5f,  1.0f, 1.0f,
			-0.5f,  0.5f,  0.5f,  0.0f, 1.0f,
			-0.5f, -0.5f,  0.5f,  0.0f, 0.0f,

			-0.5f,  0.5f,  0.5f,  1.0f, 0.0f,
			-0.5f,  0.5f, -0.5f,  1.0f, 1.0f,
			-0.5f, -0.5f, -0.5f,  0.0f, 1.0f,
			-0.5f, -0.5f, -0.5f,  0.0f, 1.0f,
			-0.5f, -0.5f,  0.5f,  0.0f, 0.0f,
			-0.5f,  0.5f,  0.5f,  1.0f, 0.0f,

			0.5f,  0.5f,  0.5f,  1.0f, 0.0f,
			0.5f,  0.5f, -0.5f,  1.0f, 1.0f,
			0.5f, -0.5f, -0.5f,  0.0f, 1.0f,
			0.5f, -0.5f, -0.5f,  0.0f, 1.0f,
			0.5f, -0.5f,  0.5f,  0.0f, 0.0f,
			0.5f,  0.5f,  0.5f,  1.0f, 0.0f,

			-0.5f, -0.5f, -0.5f,  0.0f, 1.0f,
			 0.5f, -0.5f, -0.5f,  1.0f, 1.0f,
			 0.5f, -0.5f,  0.5f,  1.0f, 0.0f,
			 0.5f, -0.5f,  0.5f,  1.0f, 0.0f,
			-0.5f, -0.5f,  0.5f,  0.0f, 0.0f,
			-0.5f, -0.5f, -0.5f,  0.0f, 1.0f,

			-0.5f,  0.5f, -0.5f,  0.0f, 1.0f,
			 0.5f,  0.5f, -0.5f,  1.0f, 1.0f,
			 0.5f,  0.5f,  0.5f,  1.0f, 0.0f,
			 0.5f,  0.5f,  0.5f,  1.0f, 0.0f,
			-0.5f,  0.5f,  0.5f,  0.0f, 0.0f,
			-0.5f,  0.5f, -0.5f,  0.0f, 1.0f
		};

		//std::array<std::uint16_t, 6> indices = {
		//	0, 1, 3,
		//	1, 2, 3
		//};

		auto vertexShaderSource = utils::loader::LoadFileToByteVector("../../../../Assets/Shaders/basic.vert.glsl");
		auto fragmentShaderSource = utils::loader::LoadFileToByteVector("../../../../Assets/Shaders/basic.frag.glsl");

		s_testResourceManager = std::make_unique<rhi::ResourceManager>(this);
		s_testResourceManager->LoadShader("basic", {
			{
				{ rhi::ShaderStage::Vertex, vertexShaderSource },
				{ rhi::ShaderStage::Fragment, fragmentShaderSource }
			}
		});

		s_testResourceManager->LoadMesh("quad", {
			.vertexData = std::span<const std::byte>(
				reinterpret_cast<const std::byte*>(vertices.data()),
				vertices.size() * sizeof(float)
			),
			.vertexCount = vertices.size() / 5,
			/*.indexData = std::span<const std::byte>(
				reinterpret_cast<const std::byte*>(indices.data()),
				indices.size() * sizeof(std::uint16_t)
			),*/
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

		auto box_material = s_testResourceManager->LoadMaterial("box_material", s_testResourceManager->GetShader("basic").get());
		box_material->SetBaseColor(1.0f, 1.0f, 0.0f, 1.0f);

		auto texture = utils::loader::LoadImage("../../../../Assets/Images/box.jpg");
		Texture::Description textureDesc {
			.data = texture.pixels,
			.width = texture.width,
			.height = texture.height,
			.format = rhi::Texture::Format::RGBA8
		};

		auto box_texture = s_testResourceManager->LoadTexture("box_texture", textureDesc);
		box_material->SetBaseColorTexture(box_texture.get());
		
		utils::loader::FreeImage(texture);

		s_testScene = std::make_unique<scene::Scene>();
		s_testSceneRenderer = std::make_unique<SceneRenderer>(s_testResourceManager.get(), this);
		
		auto quad = s_testScene->CreateEntity();
		s_testScene->AddComponent<scene::component::Mesh>(quad, "quad", "box_material");
		auto& quad_trans = s_testScene->AddComponent<scene::component::Transform>(quad);
		quad_trans.rotation = glm::angleAxis(glm::radians(60.0f), glm::vec3(0.0f, 1.0f, 0.0f));

		return true;
	}
	void Renderer::BeginFrame()
	{
		glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
		glClearColor(0.2f, 0.3f, 0.3f, 1.0f);

		s_testSceneRenderer->Render(s_testScene.get());
	}
	void Renderer::EndFrame()
	{
		m_window->SwapBuffers();
	}
	std::unique_ptr<rhi::Mesh> Renderer::CreateMesh()
	{
		return std::make_unique<Mesh>();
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
	std::unique_ptr<rhi::Pipeline> Renderer::CreatePipeline()
	{
		return nullptr;
	}
}