#pragma once

namespace graphics::rhi
{
	class Shader;

	class Pipeline
	{
	public:
		struct Description
		{
			Shader* shader{ nullptr };
			// Extend with blend/depth/stencil state as needed
		};

		virtual ~Pipeline() = default;

		virtual bool Initialize(const Description& desc) = 0;

		virtual void Bind() const = 0;
	};
}