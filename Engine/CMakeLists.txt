project(Engine)

add_library(${PROJECT_NAME} STATIC
	"${CMAKE_CURRENT_SOURCE_DIR}/src/Application/Application.cpp"
	"${CMAKE_CURRENT_SOURCE_DIR}/src/Application/Engine/Engine.cpp"
	"${CMAKE_CURRENT_SOURCE_DIR}/src/Platform/Window/Window.cpp" 
	"${CMAKE_CURRENT_SOURCE_DIR}/src/Graphics/OpenGL/Renderer/Renderer.cpp" 
	"${CMAKE_CURRENT_SOURCE_DIR}/src/Graphics/OpenGL/Shader/Shader.cpp" 
	"${CMAKE_CURRENT_SOURCE_DIR}/src/Utils/Loader/FileLoader.cpp"
	"${CMAKE_CURRENT_SOURCE_DIR}/src/Graphics/OpenGL/Buffers/VertexBuffer/VertexBuffer.cpp" 
	"${CMAKE_CURRENT_SOURCE_DIR}/src/Graphics/OpenGL/Buffers/VertexInputLayout/VertexInputLayout.cpp"
	"${CMAKE_CURRENT_SOURCE_DIR}/src/Utils/Time/Time.cpp"
)

target_include_directories(${PROJECT_NAME} PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/src")

target_link_libraries(${PROJECT_NAME} 
	PUBLIC
		glfw
		glad
)

add_dependencies(${PROJECT_NAME} Shaders_GLSL)
#add_dependencies(${PROJECT_NAME} Shaders_SPIRV)