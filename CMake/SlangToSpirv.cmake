find_program(SLANGC_EXECUTABLE NAMES slangc HINTS ${CMAKE_SOURCE_DIR}/tools REQUIRED)

set(SHADER_DIR "${CMAKE_SOURCE_DIR}/Assets/Shaders")

set(SLANG_BASIC          "${SHADER_DIR}/basic.slang")
set(BASIC_VERT_SPV       "${SHADER_DIR}/basic.vert.spv")
set(BASIC_FRAG_SPV       "${SHADER_DIR}/basic.frag.spv")

add_custom_command(
    OUTPUT
        ${BASIC_VERT_SPV}
        ${BASIC_FRAG_SPV}
    COMMAND ${SLANGC_EXECUTABLE}
        "${SLANG_BASIC}"
        -entry vertexMain
        -stage vertex
        -target spirv
        -profile spirv_1_5
        -o "${BASIC_VERT_SPV}"
    COMMAND ${SLANGC_EXECUTABLE}
        "${SLANG_BASIC}"
        -entry fragmentMain
        -stage fragment
        -target spirv
        -profile spirv_1_5
        -o "${BASIC_FRAG_SPV}"
    DEPENDS
        ${SLANG_BASIC}
    COMMENT "Compiling Slang shader 'basic.slang' to SPIR-V"
    VERBATIM
)

add_custom_target(Shaders_SPIRV
    DEPENDS
        ${BASIC_VERT_SPV}
        ${BASIC_FRAG_SPV}
)