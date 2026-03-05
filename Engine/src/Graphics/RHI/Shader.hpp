#pragma once

#include <string>
#include <string_view>
#include <span>
#include <vector>
#include <memory>

namespace graphics::rhi
{
    enum class ShaderStage
    {
        Vertex,
        Fragment,
        Compute
    };

    struct ShaderModuleDesc
    {
        ShaderStage stage;
        std::span<const std::byte> bytecode;
    };

    class IShaderModule
    {
    public:
		virtual ~IShaderModule() = default;
		virtual ShaderStage GetStage() const = 0;
    };

    struct ShaderPipelineDescription
    {
        std::vector<ShaderModuleDesc> shaderModules;
		// Blend-/depth states, vertex input layout, etc. can be added here as needed
	};

    class Shader
    {
    public:
		virtual ~Shader() = default;

		virtual bool Initialize(const ShaderPipelineDescription& desc) = 0;

		virtual void Bind() const = 0;
		virtual void Unbind() const = 0;

        virtual void SetInt(std::string_view path, std::int32_t value) const = 0;
		virtual void SetFloat(std::string_view path, float value) const = 0;
        virtual void SetBool(std::string_view path, bool value) const = 0;
        virtual void SetVec(std::string_view path, std::span<const float> value) const = 0;
        virtual void SetMat(
            std::string_view path, 
            std::span<const float> value, 
            std::uint32_t rows, 
            std::uint32_t cols, 
            bool transpose = false) const = 0;
    };
}