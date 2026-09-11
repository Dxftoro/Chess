#pragma once

#include <visualray.h>
#include "board_entity_grid.h"

class PieceKillingSystem {
private:
	vray::GameContext& ctx;

	void onPieceKilled(entt::registry& world, entt::entity entity);

public:
	PieceKillingSystem(vray::GameContext& ctx);
};