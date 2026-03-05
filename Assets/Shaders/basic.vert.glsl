#version 450
layout(row_major) uniform;
layout(row_major) buffer;

#line 60 0
layout(location = 0)
out vec2 entryPointParam_vertexMain_texCoord_0;


#line 60
layout(location = 0)
in vec3 input_position_0;


#line 60
layout(location = 1)
in vec2 input_texCoord_0;


#line 69
struct VertexOutput_0
{
    vec2 texCoord_0;
    vec4 position_0;
};


uniform mat4 model;
uniform mat4 view;
uniform mat4 projection;

#line 96
void main()
{
    VertexOutput_0 output_0;
    output_0.position_0 = projection * view * model * vec4(input_position_0, 1.0);
    output_0.texCoord_0 = input_texCoord_0;
    VertexOutput_0 _S1 = output_0;

#line 101
    entryPointParam_vertexMain_texCoord_0 = output_0.texCoord_0;

#line 101
    gl_Position = _S1.position_0;

#line 101
    return;
}

