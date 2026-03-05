//struct VertexInput
//{
//    [[vk::location(0)]]
//	float3 position : POSITION;
//
//    [[vk::location(1)]]
//	float2 texCoord : TEXCOORD0;
//};
//
//struct VertexOutput
//{
//
//    [[vk::location(0)]]
//	float2 texCoord : TEXCOORD0;
//
//	float4 position : SV_POSITION;
//};
//
//struct MaterialParams
//{
//    float4 baseColor;
//    bool useBaseColorTex;
//};
//
//[[vk::binding(0)]]
//ConstantBuffer<MaterialParams> gMaterial;
//
//[[vk::binding(1)]]
//Texture2D gBaseColorTex;
//
//[[vk::binding(2)]]
//SamplerState gBaseColorSampler;
//
//[shader("vertex")]
//VertexOutput vertexMain(VertexInput input)
//{
//    VertexOutput output;
//    output.position = float4(input.position, 1.0);
//    output.texCoord = input.texCoord;
//    return output;
//}
//
//[shader("fragment")]
//float4 fragmentMain(VertexOutput input) : SV_TARGET
//{
//	if (gMaterial.useBaseColorTex)
//    {
//        return gBaseColorTex.Sample(gBaseColorSampler, input.texCoord);
//    }
//    else
//    {
//        return gMaterial.baseColor;
//    }
//}

// =====================
// Vertex Input
// =====================

struct VertexInput
{
    [[vk::location(0)]]
    float3 position;

    [[vk::location(1)]]
    float2 texCoord;
};

struct VertexOutput
{
    [[vk::location(0)]]
    float2 texCoord;

    float4 position : SV_POSITION;
};

// =====================
// Uniforms (plain - no UBO, compatible with glUniform* calls)
// =====================

uniform float4 gMaterial_baseColor;
uniform bool   gMaterial_useBaseColorTex;

// =====================
// Texture + Sampler
// =====================

[[vk::binding(1)]]
Sampler2D gBaseColorTex;

// =====================
// Vertex Shader
// =====================

[shader("vertex")]
VertexOutput vertexMain(VertexInput input)
{
    VertexOutput output;
    output.position = float4(input.position, 1.0);
    output.texCoord = input.texCoord;
    return output;
}

// =====================
// Fragment Shader
// =====================

[shader("fragment")]
float4 fragmentMain(VertexOutput input) : SV_TARGET
{
    if (gMaterial_useBaseColorTex)
    {
        return gBaseColorTex.Sample(input.texCoord);
    }
    else
    {
        return gMaterial_baseColor;
    }
}