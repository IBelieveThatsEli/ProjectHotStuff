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
	"${CMAKE_CURRENT_SOURCE_DIR}/src/Graphics/RHI/Renderer.cpp"
	"${CMAKE_CURRENT_SOURCE_DIR}/src/Graphics/RHI/Managers/ResourceManager.cpp"
	"${CMAKE_CURRENT_SOURCE_DIR}/src/Scene/Scene.cpp" 
	"${CMAKE_CURRENT_SOURCE_DIR}/src/Graphics/SceneRenderer/SceneRenderer.cpp"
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
)

add_dependencies(${PROJECT_NAME} Shaders_GLSL)
#add_dependencies(${PROJECT_NAME} Shaders_SPIRV)