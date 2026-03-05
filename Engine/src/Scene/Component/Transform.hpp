#pragma once

#define GLM_ENABLE_EXPERIMENTAL
#include <glm/vec3.hpp>
#include <glm/mat4x4.hpp>
#include <glm/gtx/quaternion.hpp>
#include <glm/ext/matrix_transform.hpp>


namespace scene::component
{
	struct Transform
	{
		glm::vec3 position{ 0.0f, 0.0f, 0.0f };
		glm::quat rotation{ glm::identity<glm::quat>() };
		glm::vec3 scale{ 1.0f, 1.0f, 1.0f };

		glm::mat4 GetModelMatrix() const {
			return glm::translate(glm::mat4(1.0f), position) 
				* glm::toMat4(rotation) 
				* glm::scale(glm::mat4(1.0f), scale);
		}
	};
}