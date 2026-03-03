#include "Renderer.hpp"

#include <glad/gl.h>
#include <GLFW/glfw3.h>

#include "Platform/Window/Window.hpp"

//temporarilty ambiosious
#include <array>
#include <format>
#include "Core/Utils/Loader/FileLoader.hpp"
#include "Graphics/OpenGL/Shader/Shader.hpp"
#include "Graphics/OpenGL/Buffers/VertexBuffer/VertexBuffer.hpp"
#include "Graphics/OpenGL/Buffers/VertexInputLayout/VertexInputLayout.hpp"
#include "Runtime/EventBus/EventBus.hpp"

#define NK_INCLUDE_FIXED_TYPES
#define NK_INCLUDE_STANDARD_IO
#define NK_INCLUDE_STANDARD_VARARGS
#define NK_INCLUDE_DEFAULT_ALLOCATOR
#define NK_INCLUDE_VERTEX_BUFFER_OUTPUT
#define NK_INCLUDE_FONT_BAKING
#define NK_INCLUDE_DEFAULT_FONT
#define NK_IMPLEMENTATION
#define NK_GLFW_GL4_IMPLEMENTATION

#include "nuklear.h"
#include "nuklear_glfw_gl4.h"

namespace graphics::opengl
{
	static Shader shader;
	static VertexBuffer vertexBuffer;
	static VertexInputLayout vertexInputLayout;
	struct nk_context* ctx;

	Renderer::Renderer(platform::Window& window)
		: m_window(window)
	{}
	bool Renderer::Initialize()
	{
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

		const int MAX_VERTEX_BUFFER = 512 * 1024;
		const int MAX_ELEMENT_BUFFER = 128 * 1024;

		struct nk_font_atlas* atlas = nullptr;

		ctx = nk_glfw3_init(
			m_window.GetHandle(), 
			NK_GLFW3_INSTALL_CALLBACKS,
			MAX_VERTEX_BUFFER,
			MAX_ELEMENT_BUFFER
		);

		nk_glfw3_font_stash_begin(&atlas);
		nk_glfw3_font_stash_end();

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
	void Renderer::BeginFrame(float dt)
	{
		nk_glfw3_new_frame();

		if (nk_begin(ctx, "Hello",
			nk_rect(50, 50, 220, 200),
			NK_WINDOW_BORDER | NK_WINDOW_MOVABLE /* | NK_WINDOW_TITLE*/))
		{
			nk_layout_row_dynamic(ctx, 30, 1);
			nk_label(ctx, std::format("FPS: {}", dt).c_str(), NK_TEXT_LEFT);
		}
		nk_end(ctx);

		glClear(GL_COLOR_BUFFER_BIT);
		glClearColor(0.2f, 0.3f, 0.3f, 1.0f);

		shader.Bind();
		vertexInputLayout.Bind();
		glDrawArrays(GL_TRIANGLES, 0, 3);

		nk_glfw3_render(NK_ANTI_ALIASING_ON);
	}
	void Renderer::EndFrame()
	{
		m_window.SwapBuffers();
	}
}