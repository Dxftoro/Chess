#include "chess_system.h"
#include "step_system.h"
#include "components.h"

struct CompMovementMap {
	ChessBoard map;

	CompMovementMap() = default;
	CompMovementMap(ChessBoard&& _map) : map(_map) {}
	CompMovementMap(const ChessBoard& _map) : map(_map) {}

	void print() const {
		for (int i = BOARD_DIM - 1; i >= 0; i--) {
			std::string message = "";
			for (int j = 0; j < BOARD_DIM; j++) {
				message += (map.get(i, j).isNull() ? " . " : " # ");
			}
			VR_LOGINFO(message);
		}
	}
};


struct CompCorrection {
	float verticalOffset = 0.0f;
};

vray::Mesh* ChessSystem::dispatchPieceModel(PieceType type) const {
	vray::Mesh* mesh = nullptr;

	switch (type) {
	case PieceType::BISHOP:
		mesh = ctx.meshes.get("bishop");
		break;

	case PieceType::KING:
		mesh = ctx.meshes.get("king");
		break;

	case PieceType::KNIGHT:
		mesh = ctx.meshes.get("knight");
		break;

	case PieceType::PAWN:
		mesh = ctx.meshes.get("pawn");
		break;

	case PieceType::QUEEN:
		mesh = ctx.meshes.get("queen");
		break;

	case PieceType::ROOK:
		mesh = ctx.meshes.get("rook");
		break;

	default:
		mesh = ctx.meshes.get("pawn");
	}

	return mesh;
}

void ChessSystem::setCellHighlight(entt::entity entity, CellHighlight state) {
	if (state == CellHighlight::DISABLED) {
		ctx.world.remove<vray::CompRenderable>(entity);
		return;
	}

	auto size = ctx.world.get<vray::CompTransform>(entity).getSize();

	vray::CompRenderable renderable(
		ctx.meshes.get("cube"),
		ctx.textures.get("generic")
	);

	glm::vec3 highlightColor = CELL_EMPTY;
	if (state == CellHighlight::ENEMY) highlightColor = CELL_ENEMY;
	else if (state == CellHighlight::EMPTY_PAIR) highlightColor *= 0.75f;

	renderable.material = {
		.ka = highlightColor,
		.kd = highlightColor,
		.ks = highlightColor,
		.shininess = 128.0f
	};

	ctx.world.emplace<vray::CompRenderable>(entity, renderable);

	auto& transform = ctx.world.get<vray::CompTransform>(entity);
	transform.setSize(size);
}

glm::vec3 ChessSystem::centerPieceOnCell(
	vray::CompTransform& piece,
	const vray::CompTransform& cell,
	entt::entity pieceEntity) {

	const glm::vec3& cellPosition = cell.getPosition();
	float offsetY = ctx.world.get<CompCorrection>(pieceEntity).verticalOffset;

	return glm::vec3 {
		cellPosition.x,
		(cellPosition.y + (piece.getSize().y * 0.5f)) - offsetY, // !!!
		cellPosition.z
	};
}

void ChessSystem::onPieceAdded(entt::registry& world, entt::entity entity) {
	auto& piece = world.get<CompPiece>(entity);
	vray::Mesh* mesh = dispatchPieceModel(piece.type);
	vray::CompRenderable renderable(mesh, ctx.textures.get("generic"));

	glm::vec3 teamColor;
	if (piece.team == PieceTeam::WHITE) teamColor = TEAM_WHITE;
	else teamColor = TEAM_BLACK;

	renderable.material = {
		.ka = teamColor,
		.kd = teamColor,
		.ks = teamColor,
		.shininess = 32.0f
	};

	/*
	
	FIXME: If a renderable component will be emplaced before a transform,
	bug will happen here. 
	
	APPEARANCE: it will copy piece's transform to cell's transform on which it's placed

	*/

	world.emplace<vray::CompTransform>(entity);
	world.emplace<vray::CompRenderable>(entity, renderable);

	auto& transform = world.get<vray::CompTransform>(entity);
	transform.setSize(renderable.mesh->getBaseSize() * 2.23f);
	
	assert(world.valid(piece.cell) || "Piece cell is invalid!");
	auto& cellData = world.get<CompCell>(piece.cell);
	chessProcessor.spawn(piece.type, piece.team, cellData.y, cellData.x);

	auto& cellTransform = world.get<vray::CompTransform>(piece.cell);
	const glm::vec3& cellPosition = cellTransform.getPosition();
	const glm::vec3& cellSize = cellTransform.getSize();

	float aabbCenterY = (mesh->getAabbMin().y + mesh->getAaabbMax().y) * 0.5f;
	float scaleY = transform.getSize().y / mesh->getBaseSize().y;
	world.emplace<CompCorrection>(entity, CompCorrection{ aabbCenterY * scaleY });

	//VR_LOGINFO(glm::to_string(cellSize));

	transform.setPosition(centerPieceOnCell(transform, cellTransform, entity));
	//transform.setPosition(cellPosition);

	if (piece.type == PieceType::KNIGHT) {
		transform.setRotation({
			0.0f,
			glm::radians(piece.team == PieceTeam::WHITE ? -90 : 90.0f),
			0.0f
		});
	}

	std::string pieceTeam = pieceTeamToString(piece.team);
	std::string pieceType = pieceTypeToString(piece.type);
	std::string pieceStr = pieceTeam + " " + pieceType;

	//VR_LOGIMPORTANT(pieceStr + ": aabb min " + glm::to_string(mesh->getAabbMin()) + " aabb max " + glm::to_string(mesh->getAaabbMax()));

	vray::CompHitbox hitbox = {
		.shapeType = vray::CompHitbox::ShapeType::BOX,
		.physType = vray::CompHitbox::PhysType::KINEMATIC, // !!!
		.size = transform.getSize(),
		.radius = 10,
		.mass = 1.0f
	};
	world.emplace<vray::CompHitbox>(entity, hitbox);
}

CellHighlight defineHighlightState(ChessProcessor& processor, PieceTeam team, uint32_t i, uint32_t j) {
	CellData data = processor.getBoard().get(i, j);

	if (!data.isNull() && team != data.getTeam()) return CellHighlight::ENEMY;
	if ((j + (uint32_t)(i % 2 != 0)) % 2 != 0) return CellHighlight::EMPTY_ODD;
	return CellHighlight::EMPTY_PAIR;
}

void ChessSystem::onPieceSelected(entt::registry& world, entt::entity entity) {
	VR_LOGIMPORTANT("Piece selected");

	auto& piece = world.get<CompPiece>(entity);
	
	assert(world.valid(piece.cell) || "Piece cell is invalid!");
	auto& cell = world.get<CompCell>(piece.cell);

	/*	If it's a type of piece that can have a long ways to move,
		we will check it by creating a movement map
	*/
	if (piece.type == PieceType::BISHOP
		|| piece.type == PieceType::QUEEN
		|| piece.type == PieceType::ROOK
		|| piece.type == PieceType::PAWN) {

		auto& map = world.emplace_or_replace<CompMovementMap>(
			entity,
			std::move(chessProcessor.createMovementMap(cell.y, cell.x))
		);

		map.print();

		for (uint32_t i = 0; i < BOARD_DIM; i++) {
			for (uint32_t j = 0; j < BOARD_DIM; j++) {
				if (!map.map.get(i, j).isNull()) {
					setCellHighlight(
						grid.get(j, i),
						defineHighlightState(chessProcessor, piece.team, i, j)
					);
				}
			}
		}

		return;
	}

	for (uint32_t i = 0; i < BOARD_DIM; i++) {
		for (uint32_t j = 0; j < BOARD_DIM; j++) {
			if (chessProcessor.canMove(cell.y, cell.x, i, j)) {
				bool enemy = piece.team != chessProcessor.getBoard().get(i, j).getTeam();
				setCellHighlight(
					grid.get(j, i),
					defineHighlightState(chessProcessor, piece.team, i, j)
				);
			}
		}
	}
}

void ChessSystem::onPieceDeselected(entt::registry& world, entt::entity entity) {
	for (uint32_t i = 0; i < BOARD_DIM; i++) {
		for (uint32_t j = 0; j < BOARD_DIM; j++) {
			setCellHighlight(grid.get(j, i), CellHighlight::DISABLED);
		}
	}
}

ChessSystem::ChessSystem(vray::GameContext& _ctx, const BoardEntityGrid& _grid)
	: ctx(_ctx), grid(_grid), selectedPiece(entt::null), movementDuration(0.5f) {
	ctx.world.on_construct<CompPiece>().connect<&ChessSystem::onPieceAdded>(this);
	ctx.world.on_construct<CompPieceSelected>().connect<&ChessSystem::onPieceSelected>(this);
	ctx.world.on_destroy<CompPieceSelected>().connect<&ChessSystem::onPieceDeselected>(this);
}

void ChessSystem::moveToCell(entt::entity entity) {
	assert(ctx.world.valid(selectedPiece) || "Selected piece must be valid!");

	auto& piece = ctx.world.get<CompPiece>(selectedPiece);
	auto target = ctx.world.get<CompCell>(entity);

	assert(ctx.world.valid(piece.cell) || "Selected piece must be in a valid cell!");

	auto start = ctx.world.get<CompCell>(piece.cell);

	auto* map = ctx.world.try_get<CompMovementMap>(selectedPiece);
	if (map && map->map.get(target.y, target.x).isNull()) return;

	std::optional<CellData> data = chessProcessor.move(start.y, start.x, target.y, target.x);
	if (!data) {
		VR_LOGINFO("No data found at this cell");
		return;
	}
	else if (!data->isNull()) {
		std::string pieceTeamStr = pieceTeamToString(data->getTeam());
		std::string pieceTypeStr = pieceTypeToString(data->getType());

		VR_LOGINFO("Killing " + pieceTeamStr +" " + pieceTypeStr);
		entt::entity pieceToKill = ctx.world.get<CompCell>(grid.get(target.x, target.y)).piece;
		VR_LOGIMPORTANT(STR((uint32_t)pieceToKill) + " " + STR((uint32_t)selectedPiece));
		if (ctx.world.valid(pieceToKill)) killPiece(pieceToKill);
	}

	piece.state = PieceState::MOVING;
	if (!ctx.world.valid(selectedPiece)) VR_LOGIMPORTANT("Selected piece is not valid!");

	VR_LOGIMPORTANT("========================");
	ctx.world.emplace<CompPieceTarget>(selectedPiece).cell = entity;
	VR_LOGWARN("Moving callback ended");
}

void ChessSystem::update(float deltaTime, StepSystem* stepSystem) {
	auto pieceView = ctx.world.view<CompPiece, vray::CompTransform>();

	pieceView.each([this, deltaTime, stepSystem](
		entt::entity entity, CompPiece& piece, vray::CompTransform& transform) {
		
		if (piece.state == PieceState::MOVING) {
			auto& target = ctx.world.get<CompPieceTarget>(entity);
			auto& start = ctx.world.get<vray::CompTransform>(piece.cell);
			auto& end = ctx.world.get<vray::CompTransform>(target.cell);
			
			target.progress += deltaTime / movementDuration;
			transform.setPosition(glm::mix(
				centerPieceOnCell(transform, start, entity),
				centerPieceOnCell(transform, end, entity),
				target.progress
			));

			if (target.progress >= 1.0f) piece.state = PieceState::MOVING_END;
		}
		else if (piece.state == PieceState::MOVING_END) {
			VR_LOGIMPORTANT("Piece ended moving!");

			entt::entity target = ctx.world.get<CompPieceTarget>(entity).cell;
			ctx.world.get<CompCell>(piece.cell).piece = entt::null;
			piece.cell = target;
			ctx.world.get<CompCell>(target).piece = entity;

			transform.setPosition(centerPieceOnCell(transform, ctx.world.get<vray::CompTransform>(target), entity));
			//transform.setPosition(ctx.world.get<vray::CompTransform>(target).getPosition());

			ctx.world.remove<CompPieceTarget>(entity);
			piece.state = PieceState::IDLE;

			stepSystem->switchTeam();
		}
	});
}

void ChessSystem::select(entt::entity piece) {
	if (ctx.world.get<CompPiece>(piece).state != PieceState::IDLE) {
		VR_LOGINFO("AAAA");
		return;
	}
	if (selectedPiece != entt::null) {
		VR_LOGINFO("BBBB");
		deselect(selectedPiece);
	}

	assert(piece != entt::null || "Can't select a null entity!");
	ctx.world.emplace<CompPieceSelected>(piece);
	selectedPiece = piece;
}

void ChessSystem::deselect(entt::entity piece) {
	if (selectedPiece != piece) return;
	ctx.world.remove<CompPieceSelected>(piece);
	selectedPiece = entt::null;
}

bool ChessSystem::killPiece(entt::entity piece) {
	if (!ctx.world.try_get<CompPiece>(piece)) return false;
	ctx.world.destroy(piece);
	return true;
}