#include "chess_board.h"
#include <cstring>
#include <cassert>

constexpr CellData::CellData(PieceType type, PieceTeam team)
:	vray::Strong<uint8_t>(((uint8_t)type << 1) | (uint8_t)team) {}

PieceTeam CellData::getTeam() const {
	return (value & (uint8_t)PieceTeam::WHITE) 
		? PieceTeam::WHITE : PieceTeam::BLACK;
}

PieceType CellData::getType() const {
	return (PieceType)((value & 0b11111110U) >> 1);
}

ChessBoard::ChessBoard() {
	std::memset(board, CellData::null().get(), BOARD_DIM * BOARD_DIM);
	std::memset(counts, 0, 2 * PIECE_TYPE_COUNT);
}

CellData ChessBoard::get(uint32_t row, uint32_t col) const {
	assert(row < BOARD_DIM && col < BOARD_DIM || "Invalid board dimensions!");
	return board[row][col];
}

void ChessBoard::increment(PieceType type, PieceTeam team) {
	counts[(uint8_t)team * PIECE_TYPE_COUNT + (uint8_t)type]++;
}

void ChessBoard::decrement(PieceType type, PieceTeam team) {
	counts[(uint8_t)team * PIECE_TYPE_COUNT + (uint8_t)type]--;
}

void ChessBoard::set(CellData data, uint32_t row, uint32_t col) {
	assert(row < BOARD_DIM && col < BOARD_DIM || "Invalid board dimensions!");

	CellData prev = board[row][col];

	if (!prev.isNull()) {
		decrement(prev.getType(), prev.getTeam());
	}

	board[row][col] = data;
	increment(data.getType(), data.getTeam());
}

void ChessBoard::set(PieceType type, PieceTeam team, uint32_t row, uint32_t col) {
	set(CellData(type, team), row, col);
}

void ChessBoard::reset(uint32_t row, uint32_t col) {
	set(PieceType::NONE, PieceTeam::BLACK, row, col);
}

uint8_t ChessBoard::countOfWhite(PieceType type) const {
	return counts[(uint8_t)PieceTeam::WHITE * PIECE_TYPE_COUNT + (uint8_t)type];
}

uint8_t ChessBoard::countOfBlack(PieceType type) const {
	return counts[(uint8_t)PieceTeam::BLACK * PIECE_TYPE_COUNT + (uint8_t)type];
}