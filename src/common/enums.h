#pragma once
#include <stdint.h>

#define SETBIT(BITPOS) 1 << BITPOS

enum class PieceType : uint8_t {
	BISHOP,
	KING,
	KNIGHT,
	PAWN,
	QUEEN,
	ROOK,

	/* It's important to keep the NONE type in the end of this enumeration */
	NONE
};

enum class PieceTeam : uint8_t {
	BLACK,
	WHITE
};

enum class PieceState : uint8_t {
	IDLE,
	MOVING,
	MOVING_END
};

enum class PlayerTeam : uint8_t {
	BLACK,
	WHITE,
	SPECTATOR
};

/* Some string conversations for defined enums */

const char* pieceTypeToString(PieceType type);
const char* pieceTeamToString(PieceTeam team);
const char* pieceStateToString(PieceState state);
const char* playerTeamToString(PlayerTeam team);