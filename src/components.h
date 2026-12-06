#pragma once
#include "common/enums.h"
#include <visualray/thirdparty/EnTT/entt.hpp>

struct CompCell {
	uint16_t x;
	uint16_t y;
	entt::entity piece = entt::null;
};

struct CompPiece {
	entt::entity cell = entt::null;
	PieceType type = PieceType::PAWN;
	PieceTeam team = PieceTeam::WHITE;
	PieceState state = PieceState::IDLE;
	bool dead = false;
};

struct CompPieceTarget {
	entt::entity cell = entt::null;
	float progress = 0.0f;
};

/* Tag-components */

struct CompPieceSelected {
	bool dummy = true;
};

struct CompPieceKilled {
	bool dummy = true;
};

struct CompKingAttacked {
	bool dummy = true;
};

struct CompKingStalemate {
	bool dummy = true;
};