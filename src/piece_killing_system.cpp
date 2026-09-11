#include "piece_killing_system.h"
#include "components.h"

void PieceKillingSystem::onPieceKilled(entt::registry& world, entt::entity entity) {
	VR_LOGWARN("Killing piece!");
	ctx.world.destroy(entity);
	VR_LOGWARN("Piece killed");
}

PieceKillingSystem::PieceKillingSystem(vray::GameContext& _ctx) : ctx(_ctx) {
	ctx.world.on_construct<CompPieceKilled>().connect<&PieceKillingSystem::onPieceKilled>(this);
}