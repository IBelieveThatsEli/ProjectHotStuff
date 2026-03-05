#version 450 core

layout(location = 0) in  vec2 input_texCoord_0;
layout(location = 0) out vec4 entryPointParam_fragmentMain_0;

uniform vec4      gMaterial_baseColor;
uniform bool      gMaterial_useBaseColorTex;
uniform sampler2D gBaseColorTex_0;

void main()
{
    if (gMaterial_useBaseColorTex)
        entryPointParam_fragmentMain_0 = texture(gBaseColorTex_0, input_texCoord_0);
    else
        entryPointParam_fragmentMain_0 = gMaterial_baseColor;
}