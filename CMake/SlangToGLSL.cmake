# Locate slangc; alternatively expose this as a cache variable
find_program(SLANGC_EXECUTABLE NAMES slangc HINTS ${CMAKE_SOURCE_DIR}/tools REQUIRED)

set(SHADER_DIR "${CMAKE_SOURCE_DIR}/Assets/Shaders")

# Example: basic.slang → basic.vert.glsl / basic.frag.glsl
set(SLANG_BASIC          "${SHADER_DIR}/basic.slang")
set(BASIC_VERT_GLSL      "${SHADER_DIR}/basic.vert.glsl")
set(BASIC_FRAG_GLSL      "${SHADER_DIR}/basic.frag.glsl")

add_custom_command(
    OUTPUT
        ${BASIC_VERT_GLSL}
        ${BASIC_FRAG_GLSL}
    COMMAND ${SLANGC_EXECUTABLE}
        "${SLANG_BASIC}"
        -entry vertexMain
        -stage vertex
        -target glsl
        -profile glsl_400
        -o "${BASIC_VERT_GLSL}"
    COMMAND ${SLANGC_EXECUTABLE}
        "${SLANG_BASIC}"
        -entry fragmentMain
        -stage fragment
        -target glsl
        -profile glsl_400
        -o "${BASIC_FRAG_GLSL}"
    DEPENDS
        ${SLANG_BASIC}
    COMMENT "Compiling Slang shader 'basic.slang' to GLSL"
    VERBATIM
)

add_custom_target(Shaders_GLSL ALL
    DEPENDS
        ${BASIC_VERT_GLSL}
        ${BASIC_FRAG_GLSL}
)