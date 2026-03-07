project(Engine)

add_library(${PROJECT_NAME} STATIC
	"${CMAKE_CURRENT_SOURCE_DIR}/src/Application/Application.cpp"
	"${CMAKE_CURRENT_SOURCE_DIR}/src/Application/Engine/Engine.cpp"
	"${CMAKE_CURRENT_SOURCE_DIR}/src/Core/Utils/Loader/FileLoader.cpp"
	"${CMAKE_CURRENT_SOURCE_DIR}/src/Core/Utils/Loader/ImageLoader.cpp"
	"${CMAKE_CURRENT_SOURCE_DIR}/src/Core/Utils/Time/Time.cpp"
	"${CMAKE_CURRENT_SOURCE_DIR}/src/Platform/Window/EventBridge.cpp"
	"${CMAKE_CURRENT_SOURCE_DIR}/src/Platform/Window/Window.cpp" 	
	"${CMAKE_CURRENT_SOURCE_DIR}/src/Graphics/Platform/OpenGL/Buffers/IndexBuffer.cpp" 
	"${CMAKE_CURRENT_SOURCE_DIR}/src/Graphics/Platform/OpenGL/Resources/Mesh.cpp" 
	"${CMAKE_CURRENT_SOURCE_DIR}/src/Graphics/Platform/OpenGL/Renderer.cpp" 
	"${CMAKE_CURRENT_SOURCE_DIR}/src/Graphics/Platform/OpenGL/Pipeline/Shader.cpp" 
	"${CMAKE_CURRENT_SOURCE_DIR}/src/Graphics/Platform/OpenGL/Buffers/VertexBuffer.cpp" 
	"${CMAKE_CURRENT_SOURCE_DIR}/src/Graphics/Platform/OpenGL/Pipeline/VertexLayout.cpp" 
	"${CMAKE_CURRENT_SOURCE_DIR}/src/Graphics/Platform/OpenGL/Resources/Material.cpp"
	"${CMAKE_CURRENT_SOURCE_DIR}/src/Graphics/Platform/OpenGL/Resources/Texture.cpp" 
	"${CMAKE_CURRENT_SOURCE_DIR}/src/Graphics/Platform/Vulkan/Renderer.cpp" 
	"${CMAKE_CURRENT_SOURCE_DIR}/src/Graphics/Platform/Vulkan/Core/Instance.cpp"
	"${CMAKE_CURRENT_SOURCE_DIR}/src/Graphics/Platform/Vulkan/Core/Device.cpp"
	"${CMAKE_CURRENT_SOURCE_DIR}/src/Graphics/Platform/Vulkan/Core/Surface.cpp" 
	"${CMAKE_CURRENT_SOURCE_DIR}/src/Graphics/Platform/Vulkan/Core/Swapchain.cpp"
	"${CMAKE_CURRENT_SOURCE_DIR}/src/Graphics/Platform/Vulkan/Pipeline/Shader.cpp" 
	"${CMAKE_CURRENT_SOURCE_DIR}/src/Graphics/Platform/Vulkan/Pipeline/Pipeline.cpp"
	"${CMAKE_CURRENT_SOURCE_DIR}/src/Graphics/Platform/Vulkan/Commands/Commands.cpp"
	"${CMAKE_CURRENT_SOURCE_DIR}/src/Graphics/RHI/Renderer.cpp"
	"${CMAKE_CURRENT_SOURCE_DIR}/src/Graphics/RHI/Managers/ResourceManager.cpp"
	"${CMAKE_CURRENT_SOURCE_DIR}/src/Graphics/SceneRenderer/SceneRenderer.cpp"
	"${CMAKE_CURRENT_SOURCE_DIR}/src/Scene/Scene.cpp" 
)

target_include_directories(${PROJECT_NAME} PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/src")

target_link_libraries(${PROJECT_NAME} 
	PUBLIC
		glfw
		glad
		nuklear
		glm
		stb
		EnTT::EnTT
		volk
)