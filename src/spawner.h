#pragma once

#include "common/enums.h"
#include "board_entity_grid.h"
#include <visualray.h>

class Spawner {
private:
	vray::GameContext& game;

	void initCell(BoardEntityGrid& grid, entt::entity cellEntity, uint16_t x, uint16_t y);

public:
	Spawner(vray::GameContext& _game) : game(_game) {}

	entt::entity spawnModel(const glm::vec3& pos, const std::string& resourceName);
	entt::entity spawnChessBoard(const glm::vec3& pos);
	entt::entity spawnPiece(PieceType type, PieceTeam team, uint32_t x, uint32_t y, BoardEntityGrid& grid);
	entt::entity spawnLight(const glm::vec3& pos, const glm::vec3& color);
	entt::entity spawnCell(const glm::vec3& position, float size, float height);

	/*
		cellSize	- the size of an individual cell
		size		- the size of grid as cell count
		center		- the center point of grid
	*/
	BoardEntityGrid spawnGrid(const glm::vec3& center, const glm::vec2& sizeHeight, int size);
	void spawnFormation(BoardEntityGrid& grid);
};