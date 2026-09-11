#pragma once

#include "board_entity_grid.h"
#include <visualray.h>

class KingPieceSystem {
private:
	vray::GameContext& ctx;
	BoardEntityGrid& grid;

	void onKingAttacked(entt::registry& world, entt::entity entity);
	void onKingStalemate(entt::registry& world, entt::entity entity);

public:
	KingPieceSystem(vray::GameContext& ctx, BoardEntityGrid& grid);

	void update();
};