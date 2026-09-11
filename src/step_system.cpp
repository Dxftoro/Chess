#include "step_system.h"

StepSystem::StepSystem(ChessCameraController& _chessCamController)
:	stepDelay(1.0f),
	elapsed(0.0f),
	stepBlocked(false),
	currentTeam(PieceTeam::WHITE),
	chessCamController(_chessCamController){
}

void StepSystem::switchTeam() {
	currentTeam = (currentTeam == PieceTeam::WHITE ? PieceTeam::BLACK : PieceTeam::WHITE);
	stepBlocked = true;
	chessCamController.switchSide();
}

void StepSystem::update(float deltaTime) {
	if (!stepBlocked) return;

	elapsed += deltaTime;
	if (elapsed >= stepDelay) {
		elapsed = 0.0f;
		stepBlocked = false;
	}
}