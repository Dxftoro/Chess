#pragma once

#include <chrono>
#include "common/enums.h"
#include "controllers/chess_camera_controller.h"

class StepSystem {
	using TimePoint = std::chrono::time_point<std::chrono::steady_clock>;

private:
	/* Step delay and time elapsed in seconds*/
	float stepDelay, elapsed;
	PieceTeam currentTeam;
	bool stepBlocked;

	ChessCameraController& chessCamController;

public:
	StepSystem(ChessCameraController& chessCamController);

	void switchTeam();
	void setStepDelay(float stepDelay) { this->stepDelay = stepDelay; }
	void setStepBlocked(bool stepBlocked) { this->stepBlocked = stepBlocked; }
	void update(float deltaTime);

	float getStepDelay() const { return stepDelay; }
	PieceTeam getCurrentTeam() const { return currentTeam; }
	bool isStepBlocked() const { return stepBlocked; }
};