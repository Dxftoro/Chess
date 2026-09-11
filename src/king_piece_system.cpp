#include "king_piece_system.h"
#include "components.h"

void KingPieceSystem::onKingAttacked(entt::registry& world, entt::entity entity) {
	auto& piece = world.get<CompPiece>(entity);

	std::string pieceTeam = pieceTeamToString(piece.team);
	std::string pieceType = pieceTypeToString(piece.type);
	std::string pieceFullName = pieceTeam + pieceType;

	VR_LOGIMPORTANT(pieceFullName + " is under attack!");
}

void KingPieceSystem::onKingStalemate(entt::registry& world, entt::entity entity) {
	auto& piece = world.get<CompPiece>(entity);

	std::string pieceTeam = pieceTeamToString(piece.team);
	std::string pieceType = pieceTypeToString(piece.type);
	std::string pieceFullName = pieceTeam + pieceType;

	VR_LOGIMPORTANT(pieceFullName + " trapped in a stalemate!");
}

KingPieceSystem::KingPieceSystem(vray::GameContext& _ctx, BoardEntityGrid& _grid) 
:	ctx(_ctx), grid(_grid) {

	ctx.world.on_construct<CompKingAttacked>().connect<&KingPieceSystem::onKingAttacked>(this);
	ctx.world.on_construct<CompKingStalemate>().connect<&KingPieceSystem::onKingStalemate>(this);
}

void KingPieceSystem::update() {

}