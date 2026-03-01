#pragma once

namespace graphics
{
	class IRenderer
	{
	public:
		virtual ~IRenderer() = default;
		virtual bool Initialize() = 0;
		virtual void BeginFrame() = 0;
		virtual void EndFrame() = 0;
	};
}