#pragma once

#include "chess_board.h"	
#include <vector>
#include <optional>

class ChessProcessor {
private:
	ChessBoard board;
	std::vector<CellData> killed;

	bool isInBorders(uint32_t row, uint32_t col) const;

	template <PieceType Type>
	bool test(uint32_t dRow, uint32_t dCol, uint32_t sRow, uint32_t sCol) const;

public:
	ChessProcessor() = default;

	ChessBoard& getBoard() { return board; }
	ChessBoard createMovementMap(uint32_t row, uint32_t col) const;

	bool spawn(CellData data, uint32_t row, uint32_t col);
	bool spawn(PieceType type, PieceTeam team, uint32_t row, uint32_t col);
	bool canMove(uint32_t dRow, uint32_t dCol, uint32_t sRow, uint32_t sCol) const;

	CellData kill(uint32_t row, uint32_t col);
	std::optional<CellData> move(uint32_t dRow, uint32_t dCol, uint32_t sRow, uint32_t sCol);

	void reset();
};