#include "Shader.hpp"

#include <glad/gl.h>

#include <vector>
#include <string>
#include <cstdio>

namespace graphics::platform::opengl
{
	Shader::~Shader()
	{
		if (m_ID != 0)
		{
			glDeleteProgram(m_ID);
			m_ID = 0;
		}
	}
	bool Shader::Initialize(const rhi::ShaderPipelineDescription& desc)
	{
		const GLuint program = glCreateProgram();
		if (program == 0)
		{
			std::fprintf(stderr, "Failed to create OpenGL shader program.\n");
			return false;
		}

		std::vector<GLuint> shaders;
		shaders.reserve(desc.shaderModules.size());

		for (const rhi::ShaderModuleDesc& module : desc.shaderModules)
		{
			GLenum shaderType = 0;
			switch (module.stage)
			{
			case rhi::ShaderStage::Vertex:   shaderType = GL_VERTEX_SHADER;   break;
			case rhi::ShaderStage::Fragment: shaderType = GL_FRAGMENT_SHADER; break;
				//case ShaderStage::Compute:  shaderType = GL_COMPUTE_SHADER;  break;
			default:
				std::fprintf(stderr, "Unsupported shader stage.\n");
				glDeleteProgram(program);
				return false;
			}

			const GLuint shader = glCreateShader(shaderType);
			if (shader == 0)
			{
				std::fprintf(stderr, "Failed to create OpenGL shader object.\n");
				glDeleteProgram(program);
				return false;
			}

			const char* sourcePtr = nullptr;
			std::string source;
			if (!module.bytecode.empty())
			{
				source.assign(
					reinterpret_cast<const char*>(module.bytecode.data()),
					module.bytecode.size());
				sourcePtr = source.c_str();
			}

			if (sourcePtr == nullptr)
			{
				std::fprintf(stderr, "Shader source is empty.\n");
				glDeleteShader(shader);
				glDeleteProgram(program);
				return false;
			}

			glShaderSource(shader, 1, &sourcePtr, nullptr);
			glCompileShader(shader);

			GLint compileStatus = GL_FALSE;
			glGetShaderiv(shader, GL_COMPILE_STATUS, &compileStatus);
			if (compileStatus != GL_TRUE)
			{
				GLint logLength = 0;
				glGetShaderiv(shader, GL_INFO_LOG_LENGTH, &logLength);
				std::string log(static_cast<size_t>(logLength), '\0');
				if (logLength > 0)
				{
					glGetShaderInfoLog(shader, logLength, nullptr, log.data());
				}
				std::fprintf(stderr, "Failed to compile shader: %s\n", log.c_str());

				glDeleteShader(shader);
				for (GLuint attached : shaders)
				{
					glDeleteShader(attached);
				}
				glDeleteProgram(program);
				return false;
			}

			glAttachShader(program, shader);
			shaders.push_back(shader);
		}

		glLinkProgram(program);
		GLint linkStatus = GL_FALSE;
		glGetProgramiv(program, GL_LINK_STATUS, &linkStatus);
		if (linkStatus != GL_TRUE)
		{
			GLint logLength = 0;
			glGetProgramiv(program, GL_INFO_LOG_LENGTH, &logLength);
			std::string log(static_cast<size_t>(logLength), '\0');
			if (logLength > 0)
			{
				glGetProgramInfoLog(program, logLength, nullptr, log.data());
			}
			std::fprintf(stderr, "Failed to link shader program: %s\n", log.c_str());

			for (GLuint shader : shaders)
			{
				glDeleteShader(shader);
			}
			glDeleteProgram(program);
			return false;
		}

		for (GLuint shader : shaders)
		{
			glDetachShader(program, shader);
			glDeleteShader(shader);
		}

		m_ID = program;
		return true;
	}
	void Shader::Bind() const
	{
		glUseProgram(m_ID);
	}
	void Shader::Unbind() const
	{
		glUseProgram(0);
	}
	void Shader::SetInt(std::string_view path, std::int32_t value) const
	{
		glUniform1iv(glGetUniformLocation(m_ID, path.data()), 1, &value);
	}
	void Shader::SetFloat(std::string_view path, float value) const
	{
		glUniform1fv(glGetUniformLocation(m_ID, path.data()), 1, &value);
	}
	void Shader::SetBool(std::string_view path, bool value) const
	{
		const std::int32_t intValue = value ? 1 : 0;
		glUniform1i(glGetUniformLocation(m_ID, path.data()), intValue);
	}
	void Shader::SetVec(std::string_view path, std::span<const float> value) const
	{	
		switch (value.size())
		{
		case 2:
			glUniform2fv(glGetUniformLocation(m_ID, path.data()), 1, value.data());
			break;
		case 3:
			glUniform3fv(glGetUniformLocation(m_ID, path.data()), 1, value.data());
			break;
		case 4:
			glUniform4fv(glGetUniformLocation(m_ID, path.data()), 1, value.data());
			break;
		default:
			std::fprintf(stderr, "Unsupported vector size for uniform: %zu\n", value.size());
			break;
		}
	}
	void Shader::SetMat(
		std::string_view path,
		std::span<const float> value,
		std::uint32_t rows,
		std::uint32_t cols,
		bool transpose) const
	{
		GLint loc = glGetUniformLocation(m_ID, path.data());
		if (loc == -1) 
			return;

		if (rows == 4 && cols == 4 && value.size() == 16)
			glUniformMatrix4fv(loc, 1, transpose ? GL_TRUE : GL_FALSE, value.data());
		else if (rows == 3 && cols == 3 && value.size() == 9)
			glUniformMatrix3fv(loc, 1, transpose ? GL_TRUE : GL_FALSE, value.data());
		else if (rows == 2 && cols == 2 && value.size() == 4)
			glUniformMatrix2fv(loc, 1, transpose ? GL_TRUE : GL_FALSE, value.data());
		else 
			std::fprintf(stderr, "Unsupported matrix size for uniform: %ux%u with %zu elements\n", rows, cols, value.size());
	}
}