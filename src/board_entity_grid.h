#pragma once

#include <visualray/thirdparty/EnTT/entt.hpp>

#define GRID_DIM	8

class BoardEntityGrid {
private:
	entt::entity grid[GRID_DIM * GRID_DIM];

public:
	BoardEntityGrid();

	entt::entity get(uint32_t x, uint32_t y) const { return grid[y * GRID_DIM + x]; }
	void set(entt::entity entity, uint32_t x, uint32_t y) { grid[y * GRID_DIM + x] = entity; }
};