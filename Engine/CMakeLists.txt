project(Engine)

add_library(${PROJECT_NAME} STATIC
	"${CMAKE_CURRENT_SOURCE_DIR}/src/Application/Application.cpp"
	"${CMAKE_CURRENT_SOURCE_DIR}/src/Application/Engine/Engine.cpp"
	"${CMAKE_CURRENT_SOURCE_DIR}/src/Platform/Window/Window.cpp" 	
	"${CMAKE_CURRENT_SOURCE_DIR}/src/Graphics/Platform/OpenGL/IndexBuffer.cpp" 
	"${CMAKE_CURRENT_SOURCE_DIR}/src/Graphics/Platform/OpenGL/Mesh.cpp" 
	"${CMAKE_CURRENT_SOURCE_DIR}/src/Graphics/Platform/OpenGL/Renderer.cpp" 
	"${CMAKE_CURRENT_SOURCE_DIR}/src/Graphics/Platform/OpenGL/Shader.cpp" 
	"${CMAKE_CURRENT_SOURCE_DIR}/src/Graphics/Platform/OpenGL/VertexBuffer.cpp" 
	"${CMAKE_CURRENT_SOURCE_DIR}/src/Graphics/Platform/OpenGL/VertexLayout.cpp" 
	"${CMAKE_CURRENT_SOURCE_DIR}/src/Graphics/RHI/Renderer.cpp"
	"${CMAKE_CURRENT_SOURCE_DIR}/src/Core/Utils/Loader/FileLoader.cpp"
	"${CMAKE_CURRENT_SOURCE_DIR}/src/Core/Utils/Time/Time.cpp"
	"${CMAKE_CURRENT_SOURCE_DIR}/src/Platform/Window/EventBridge.cpp"
)

target_include_directories(${PROJECT_NAME} PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/src")

target_link_libraries(${PROJECT_NAME} 
	PUBLIC
		glfw
		glad
		nuklear
		glm
)

add_dependencies(${PROJECT_NAME} Shaders_GLSL)
#add_dependencies(${PROJECT_NAME} Shaders_SPIRV)