#pragma once

#include <visualray/thirdparty/glm/glm.hpp>

namespace vray {
	class CompCamera;
}

class ChessCameraController {
private:
	glm::vec3 pivot;
	float radius, height, pitch;
	float startAngle, currentAngle, targetAngle;
	float elapsed, duration;
	bool moving;

public:
	ChessCameraController();

	void init(const glm::vec3& pivot, const glm::vec3& startPos, float startYaw, float pitch);
	void update(float deltaTime, vray::CompCamera* camera);
	void switchSide();

	void setDuration(float duration) { this->duration = duration; }

	bool isMoving() const { return moving; }

	static float calculateCameraPitch(const glm::vec3& position, const glm::vec3& pivot);
};