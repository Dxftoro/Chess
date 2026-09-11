#include "spawner.h"
#include "components.h"
#include "board_entity_grid.h"
#include <visualray/logservice.h>

entt::entity Spawner::spawnModel(const glm::vec3& pos, const std::string& resourceName) {
	entt::entity ent = game.world.create();

	vray::CompRenderable renderable(
		game.meshes.get(resourceName),
		game.textures.get("generic")
	);

	vray::CompTransform transform;
	transform.setPosition(pos);
	//transform.setSize(renderable.mesh->getBaseSize());

	game.world.emplace<vray::CompTransform>(ent, transform);
	game.world.emplace<vray::CompRenderable>(ent, renderable);

	return ent;
}

entt::entity Spawner::spawnChessBoard(const glm::vec3& pos) {
	entt::entity ent = game.world.create();

	vray::CompRenderable renderable(
		game.meshes.get("chess_board"),
		game.textures.get("chess_board")
	);

	vray::CompTransform transform;
	transform.setPosition(pos);
	transform.setSize({ 1.0f, renderable.mesh->getBaseSize().y, 1.0f });
	//transform.setRotation({ 0.0f, -90.0f, 0.0f });
	VR_LOGIMPORTANT(glm::to_string(renderable.mesh->getBaseSize()));

	auto& t = game.world.emplace<vray::CompTransform>(ent, transform);
	game.world.emplace<vray::CompRenderable>(ent, renderable);
	//VR_LOGIMPORTANT("AAAAAAAAAAAAAAAAAA " + glm::to_string(t.getSize()));

	//auto& sound = game.world.emplace<vray::CompSound>(ent, game.sounds.get("place"));

	return ent;
}

entt::entity Spawner::spawnPiece(PieceType type, PieceTeam team, uint32_t x, uint32_t y, BoardEntityGrid& grid) {
	entt::entity piece = game.world.create();
	entt::entity cell = grid.get(x, y);

	CompPiece pieceData = {
		.cell = cell,
		.type = type,
		.team = team,
	};

	assert(pieceData.cell != entt::null || "Board grid cell is null!");

	game.world.get<CompCell>(cell).piece = piece;
	game.world.emplace<CompPiece>(piece, pieceData);
	return piece;
}

entt::entity Spawner::spawnLight(const glm::vec3& pos, const glm::vec3& color) {
	entt::entity lightEntity = game.world.create();

	vray::CompTransform transform;
	transform.setPosition(pos);
	transform.setSize({ 0.5f, 0.5f, 0.5f });

	game.world.emplace<vray::CompPointLight>(lightEntity);

	vray::CompPointLightData& lightData = game.world.get<vray::CompPointLightData>(lightEntity);
	lightData.position = glm::vec4(pos, 1.0f);
	lightData.mergeColor(color);

	game.world.emplace<vray::CompTransform>(lightEntity, transform);

	return lightEntity;
}

entt::entity Spawner::spawnCell(const glm::vec3& position, float size, float height) {
	entt::entity cell = game.world.create();

	vray::CompTransform transform;
	transform.setPosition(position);
	transform.setSize({ size, height, size });

	// transform.setSize({ size, 0.02f, size }); <- a default one

	vray::CompHitbox hitbox{
		.shapeType = vray::CompHitbox::ShapeType::BOX,
		.physType = vray::CompHitbox::PhysType::STATIC,
		.size = transform.getSize(),
		.radius = 10,
		.mass = 10.0f
	};

	//vray::CompRenderable renderable(
	//	game.meshes.get("cube"),
	//	game.textures.get("generic")
	//);

	//renderable.material = {
	//	.ka = {0.0f, 0.4f, 1.0f},
	//	.kd = {0.0f, 0.4f, 1.0f},
	//	.ks = {0.0f, 0.4f, 1.0f},
	//	.shininess = 128.0f
	//};

	//game.world.emplace_or_replace<vray::CompRenderable>(cell, renderable);

	auto& newTransform = game.world.emplace<vray::CompTransform>(cell, transform);
	game.world.emplace<vray::CompHitbox>(cell, hitbox);

	//VR_LOGIMPORTANT(glm::to_string(newTransform.getSize()));

	return cell;
}

void Spawner::initCell(BoardEntityGrid& grid, entt::entity cellEntity, uint16_t x, uint16_t y) {
	game.world.emplace<CompCell>(cellEntity, CompCell{ x, y });
	grid.set(cellEntity, x, y);
}

BoardEntityGrid Spawner::spawnGrid(const glm::vec3& center, const glm::vec2& sizeHeight, int size) {
	int cellCount = size * size;
	float cellSize = sizeHeight.x;

	const glm::vec3 cellStartPosition = {
		center.x - (cellSize * (size / 2)) + cellSize * 0.5,
		center.y,
		center.z - (cellSize * (size / 2)) + cellSize * 0.5
	};

	//VR_LOGINFO(std::to_string(cellStartPosition.x) + ", " + std::to_string(cellStartPosition.z));

	glm::vec3 cellPosition = cellStartPosition;

	CompCell cell = { size - 1, 0 };
	BoardEntityGrid grid;

	entt::entity cellEntity = spawnCell(cellPosition, cellSize, sizeHeight.y);
	initCell(grid, cellEntity, cell.x, cell.y);

	for (int i = 0; i < cellCount - 1; i++) {
		if (i > 0 && (i + 1) % size == 0) {
			cellPosition.x = cellStartPosition.x;
			cellPosition.z += cellSize;
			cell.x = size - 1;
			cell.y++;
		}
		else {
			cellPosition.x += cellSize;
			cell.x--;
		}

		entt::entity cellEntity = spawnCell(cellPosition, cellSize, sizeHeight.y);
		initCell(grid, cellEntity, cell.x, cell.y);
	}

	return grid;
}

void Spawner::spawnFormation(BoardEntityGrid& grid) {
	/* white team */
	spawnPiece(PieceType::ROOK, PieceTeam::WHITE, 0, 0, grid);
	spawnPiece(PieceType::ROOK, PieceTeam::WHITE, 7, 0, grid);
	
	spawnPiece(PieceType::KNIGHT, PieceTeam::WHITE, 1, 0, grid);
	spawnPiece(PieceType::KNIGHT, PieceTeam::WHITE, 6, 0, grid);

	spawnPiece(PieceType::BISHOP, PieceTeam::WHITE, 2, 0, grid);
	spawnPiece(PieceType::BISHOP, PieceTeam::WHITE, 5, 0, grid);

	spawnPiece(PieceType::KING, PieceTeam::WHITE, 4, 0, grid);
	spawnPiece(PieceType::QUEEN, PieceTeam::WHITE, 3, 0, grid);

	/* black team */
	spawnPiece(PieceType::ROOK, PieceTeam::BLACK, 0, 7, grid);
	spawnPiece(PieceType::ROOK, PieceTeam::BLACK, 7, 7, grid);

	spawnPiece(PieceType::KNIGHT, PieceTeam::BLACK, 1, 7, grid);
	spawnPiece(PieceType::KNIGHT, PieceTeam::BLACK, 6, 7, grid);

	spawnPiece(PieceType::BISHOP, PieceTeam::BLACK, 2, 7, grid);
	spawnPiece(PieceType::BISHOP, PieceTeam::BLACK, 5, 7, grid);

	spawnPiece(PieceType::KING, PieceTeam::BLACK, 4, 7, grid);
	spawnPiece(PieceType::QUEEN, PieceTeam::BLACK, 3, 7, grid);

	/* both team pawns */
	for (uint32_t i = 0; i < GRID_DIM; i++) {
		spawnPiece(PieceType::PAWN, PieceTeam::WHITE, i, 1, grid);
		spawnPiece(PieceType::PAWN, PieceTeam::BLACK, i, 6, grid);
	}
}
