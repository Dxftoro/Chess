#include "chess_camera_controller.h"
#include <visualray.h>

ChessCameraController::ChessCameraController() {
	pivot = glm::vec3();

	radius = 0.0f;
	height = 0.0f;
	pitch = 0.0f;

	startAngle = 0.0f;
	currentAngle = 0.0f;
	targetAngle = 0.0f;

	elapsed = 0.0f;
	duration = 1.0f;

	moving = false;
}

void ChessCameraController::init(const glm::vec3& pivot, const glm::vec3& startPos, float startYaw, float pitch) {
	this->pivot = pivot;
	this->pitch = pitch;

	glm::vec2 offset = { startPos.x - pivot.x, startPos.z - pivot.z };
	radius = glm::length(offset);
	height = startPos.y;

	currentAngle = startYaw;
	targetAngle = startYaw;
}

void ChessCameraController::update(float deltaTime, vray::CompCamera* camera) {
	if (!moving) return;

	elapsed += deltaTime;
	float clamped = glm::clamp(elapsed / duration, 0.0f, 1.0f);
	float eased = clamped * clamped * (3.0f - 2.0f * clamped);

	currentAngle = glm::mix(startAngle, targetAngle, eased);

	float radians = glm::radians(currentAngle);
	glm::vec3 position = {
		pivot.x - radius * glm::cos(radians),
		height,
		pivot.z - radius * glm::sin(radians)
	};

	if (elapsed >= duration) {
		moving = false;
		currentAngle = targetAngle;
	}

	camera->setPosition(position);
	camera->setRotation({ currentAngle, pitch, 0.0f });
}

void ChessCameraController::switchSide() {
	startAngle = currentAngle;
	targetAngle = startAngle + 180.0f;
	elapsed = 0.0f;
	moving = true;
}

float ChessCameraController::calculateCameraPitch(const glm::vec3& position, const glm::vec3& pivot) {
	float k = (pivot.y - position.y) / (pivot.z - position.z);
	return glm::atan(k);
}