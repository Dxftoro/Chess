#include "board_entity_grid.h"
#include <cstring>

BoardEntityGrid::BoardEntityGrid() {
	std::fill_n(grid, GRID_DIM * GRID_DIM, entt::null);
}