#include "enums.h"

const char* pieceTypeToString(PieceType type) {
	 switch (type) {
	 case PieceType::BISHOP: return "BISHOP";
	 case PieceType::KING: return "KING";
	 case PieceType::KNIGHT: return "KNIGHT";
	 case PieceType::PAWN: return "PAWN";
	 case PieceType::QUEEN: return "QUEEN";
	 case PieceType::ROOK: return "ROOK";
	 case PieceType::NONE: return "NONE";
	 default: return "NONE";
	 }
}

const char* pieceTeamToString(PieceTeam team) {
	switch (team) {
	case PieceTeam::BLACK: return "BLACK";
	case PieceTeam::WHITE: return "WHITE";
	default: return "BLACK";
	}
}

const char* pieceStateToString(PieceState state) {
	switch (state) {
	case PieceState::IDLE: return "IDLE";
	case PieceState::MOVING: return "MOVING";
	case PieceState::MOVING_END: return "MOVING_END";
	default: return "IDLE";
	}
}