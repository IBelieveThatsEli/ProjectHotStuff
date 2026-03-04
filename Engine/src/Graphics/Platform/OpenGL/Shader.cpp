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
}