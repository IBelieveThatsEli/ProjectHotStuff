struct VertexInput
{
	float3 position : POSITION;
};

struct VertexOutput
{
	float4 position : SV_POSITION;
};

[shader("vertex")]
VertexOutput vertexMain(VertexInput input)
{
	VertexOutput output;
	output.position = float4(input.position, 1.0);
	return output;
}

[shader("fragment")]
float4 fragmentMain() : SV_TARGET
{
	return float4(1.0, 0.0, 0.0, 1.0); // Red color
}