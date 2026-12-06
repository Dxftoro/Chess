#pragma once

#include <visualray.h>
#include "common/chess_processor.h"
#include "board_entity_grid.h"

#define TEAM_BLACK { 0.12f, 0.12f, 0.12f }
#define TEAM_WHITE { 1.0f, 1.0f, 1.0f }
#define CELL_ENEMY { 1.0f, 0.0f, 0.0f }
#define CELL_EMPTY { 0.0f, 0.4f, 1.0f }

enum class CellHighlight {
	EMPTY_ODD,
	EMPTY_PAIR,
	ENEMY,
	DISABLED
};

class StepSystem;

class ChessSystem {
private:
	vray::GameContext& ctx;
	ChessProcessor chessProcessor;
	BoardEntityGrid grid;
	entt::entity selectedPiece;
	float movementDuration;

	vray::Mesh* dispatchPieceModel(PieceType type) const;
	void setCellHighlight(entt::entity entity, CellHighlight state);
	glm::vec3 centerPieceOnCell(vray::CompTransform& piece, const vray::CompTransform& cell, entt::entity pieceEntity);

	void onPieceAdded(entt::registry& world, entt::entity entity);
	void onPieceSelected(entt::registry& world, entt::entity entity);
	void onPieceDeselected(entt::registry& world, entt::entity entity);

public:
	ChessSystem(vray::GameContext& ctx, const BoardEntityGrid& grid);

	void update(float deltaTime, StepSystem* stepSystem);
	void select(entt::entity piece);
	void deselect(entt::entity piece);
	void moveToCell(entt::entity cell);

	bool killPiece(entt::entity piece);

	BoardEntityGrid& getGrid() { return grid; }
	entt::entity getSelectedPiece() const { return selectedPiece; }
};