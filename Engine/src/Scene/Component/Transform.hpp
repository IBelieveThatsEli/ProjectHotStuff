#pragma once

#include <glm/vector3.hpp>
#include <glm/mat4x4.hpp>
#include <glm/gtc/quaternion.hpp>
#include <glm/gtc/matrix_transform.hpp>

namespace scene::component
{
	struct Transform
	{
		glm::vec3 position{ 0.0f, 0.0f, 0.0f };
		glm::quat rotation{ glm::identify<glm::quat>() };
		glm::vec3 scale{ 1.0f, 1.0f, 1.0f };

		glm::mat4 GetModelMatrix() const {
			return glm::translate(glm::mat4(1.0f), position) 
				* glm::toMat4(rotation) 
				* glm::scale(glm::mat4(1.0f), scale);
		}
	};
}