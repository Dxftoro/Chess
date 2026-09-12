#pragma once

#include "enums.h"
#include <visualray/util/util.h>

#define BOARD_DIM			8U
#define PIECE_TYPE_COUNT	6U

class CellData : public vray::Strong<uint8_t> {
public:
	explicit constexpr CellData(uint8_t _data) : vray::Strong<uint8_t>(_data) {}
	constexpr CellData(PieceType type, PieceTeam team);

	static constexpr CellData null() { return CellData(PieceType::NONE, PieceTeam::BLACK); }

	constexpr CellData() : vray::Strong<uint8_t>(CellData::null().get()) {}

	PieceTeam getTeam() const;
	PieceType getType() const;

	void reset() { *this = CellData::null(); }
	bool isNull() const { return this->get() == CellData::null().get(); }
};

class ChessBoard {
private:
	CellData board[BOARD_DIM][BOARD_DIM];
	uint8_t counts[2 * PIECE_TYPE_COUNT];

	void increment(PieceType type, PieceTeam team);
	void decrement(PieceType type, PieceTeam team);

public:
	ChessBoard();

	CellData get(uint32_t row, uint32_t col) const;
	void set(CellData data, uint32_t row, uint32_t col);
	void set(PieceType piece, PieceTeam team, uint32_t row, uint32_t col);
	void reset(uint32_t row, uint32_t col);
	uint8_t countOfWhite(PieceType type) const;
	uint8_t countOfBlack(PieceType type) const;
};