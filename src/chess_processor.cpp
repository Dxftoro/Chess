#include "chess_processor.h"

#include <visualray/logservice.h>

bool ChessProcessor::spawn(CellData data, uint32_t row, uint32_t col) {
	if (!board.get(row, col).isNull()) return false;
	board.set(data, row, col);
	return true;
}

bool ChessProcessor::spawn(PieceType type, PieceTeam team, uint32_t row, uint32_t col) {
	return spawn(CellData(type, team), row, col);
}

CellData ChessProcessor::kill(uint32_t row, uint32_t col) {
	CellData data = board.get(row, col);
	
	if (!data.isNull()) {
		VR_LOGINFO("Cell is not empty. Killing!");
		killed.push_back(data);
		board.reset(row, col);
	}

	return data;
}

std::optional<CellData> ChessProcessor::move(uint32_t dRow, uint32_t dCol, uint32_t sRow, uint32_t sCol) {
	if (!canMove(dRow, dCol, sRow, sCol)) return std::nullopt;

	CellData you = board.get(dRow, dCol);
	CellData enemy = kill(sRow, sCol);

	board.set(you, sRow, sCol);
	board.reset(dRow, dCol);

	return std::make_optional(enemy);
}

void ChessProcessor::reset() {
	for (uint32_t i = 0; i < BOARD_DIM; i++) {
		for (uint32_t j = 0; j < BOARD_DIM; j++) {
			board.reset(i, j);
		}
	}

	killed.clear();
}

bool ChessProcessor::isInBorders(uint32_t row, uint32_t col) const {
	return row < BOARD_DIM && col < BOARD_DIM;
}

template<>
bool ChessProcessor::test<PieceType::BISHOP>(uint32_t dRow, uint32_t dCol, uint32_t sRow, uint32_t sCol) const {
	int rowAbs = std::abs((int)dRow - (int)sRow);
	int colAbs = std::abs((int)dCol - (int)sCol);

	return rowAbs == colAbs && rowAbs && colAbs;
}

template<>
bool ChessProcessor::test<PieceType::KING>(uint32_t dRow, uint32_t dCol, uint32_t sRow, uint32_t sCol) const {
	int rowAbs = std::abs((int)dRow - (int)sRow);
	int colAbs = std::abs((int)dCol - (int)sCol);

	return rowAbs <= 1 && colAbs <= 1 && (rowAbs || colAbs);
}

template<>
bool ChessProcessor::test<PieceType::KNIGHT>(uint32_t dRow, uint32_t dCol, uint32_t sRow, uint32_t sCol) const {
	int rowAbs = std::abs((int)dRow - (int)sRow);
	int colAbs = std::abs((int)dCol - (int)sCol);

	return (rowAbs == 1 && colAbs == 2) || (rowAbs == 2 && colAbs == 1);
}

template<>
bool ChessProcessor::test<PieceType::PAWN>(uint32_t dRow, uint32_t dCol, uint32_t sRow, uint32_t sCol) const {
	int rowDiff = (int)sRow - (int)dRow;
	int colAbs = std::abs((int)sCol - (int)dCol);

	CellData pawn = board.get(dRow, dCol);
	CellData enemy = board.get(sRow, sCol);
	int direction = 1;
	uint32_t startRow = 1;

	if (pawn.getTeam() == PieceTeam::BLACK) {
		direction = -1;
		startRow = BOARD_DIM - 2;
	}

	if (!colAbs && enemy.isNull()) {
		if (rowDiff == direction) return true;
		if (rowDiff == direction * 2 && dRow == startRow) {
			return true;
		}
		return false;
	}

	else if (!enemy.isNull()
		&& enemy.getTeam() != pawn.getTeam()
		&& colAbs == 1 && rowDiff == direction) {
		return true;
	}

	return false;
}

template<>
bool ChessProcessor::test<PieceType::QUEEN>(uint32_t dRow, uint32_t dCol, uint32_t sRow, uint32_t sCol) const {
	int rowAbs = std::abs((int)dRow - (int)sRow);
	int colAbs = std::abs((int)dCol - (int)sCol);

	return (rowAbs == colAbs) || (!rowAbs || !colAbs);
}

template<>
bool ChessProcessor::test<PieceType::ROOK>(uint32_t dRow, uint32_t dCol, uint32_t sRow, uint32_t sCol) const {
	int rowAbs = std::abs((int)dRow - (int)sRow);
	int colAbs = std::abs((int)dCol - (int)sCol);

	return (rowAbs > 0 && !colAbs) || (colAbs > 0 && !rowAbs);
}

template<>
bool ChessProcessor::test<PieceType::NONE>(uint32_t dRow, uint32_t dCol, uint32_t sRow, uint32_t sCol) const {
	return false;
}

bool ChessProcessor::canMove(uint32_t dRow, uint32_t dCol, uint32_t sRow, uint32_t sCol) const {
	if (!isInBorders(dRow, dCol) || !isInBorders(sRow, sCol)) {
		return false;
	}

	CellData source = board.get(dRow, dCol);
	CellData destination = board.get(sRow, sCol);

	if (!destination.isNull() && source.getTeam() == destination.getTeam()) {
		return false;
	}

	switch (source.getType()) {
	case PieceType::BISHOP:		return test<PieceType::BISHOP>(dRow, dCol, sRow, sCol);
	case PieceType::KING:		return test<PieceType::KING>(dRow, dCol, sRow, sCol);
	case PieceType::KNIGHT:		return test<PieceType::KNIGHT>(dRow, dCol, sRow, sCol);
	case PieceType::PAWN:		return test<PieceType::PAWN>(dRow, dCol, sRow, sCol);
	case PieceType::QUEEN:		return test<PieceType::QUEEN>(dRow, dCol, sRow, sCol);
	case PieceType::ROOK:		return test<PieceType::ROOK>(dRow, dCol, sRow, sCol);
	case PieceType::NONE:		return test<PieceType::NONE>(dRow, dCol, sRow, sCol);
	default:					return false;
	}
}

ChessBoard ChessProcessor::createMovementMap(uint32_t row, uint32_t col) const {
	ChessBoard movementMap;
	CellData data = board.get(row, col);

	struct Direction {
		int32_t row;
		int32_t col;
		bool blocked;
		bool canKill;
	};

	struct Position {
		uint32_t row;
		uint32_t col;
	};

	Direction directions[8] = {
		{ -1, -1, false },
		{ 0, -1, false },
		{ 1, -1, false },
		{ 1, 0, false },
		{ 1, 1, false },
		{ 0, 1, false },
		{ -1, 1, false },
		{ -1, 0, false }
	};

	Position positions[8];
	for (uint32_t i = 0; i < 8; i++) positions[i] = { .row = row, .col = col };

	bool allBlocked;

	do {
		allBlocked = true;
		for (uint32_t i = 0; i < 8; i++) {
			if (directions[i].blocked) continue;
			allBlocked = false;

			positions[i].row += directions[i].row;
			positions[i].col += directions[i].col;

			if (!canMove(row, col, positions[i].row, positions[i].col) || directions[i].canKill) {
				directions[i].blocked = true;
			}
			else {
				CellData enemy = board.get(positions[i].row, positions[i].col);
				if (!enemy.isNull() && data.getTeam() != enemy.getTeam()) directions[i].canKill = true;
				movementMap.set(data, positions[i].row, positions[i].col);
			}
		}
	} while (!allBlocked);

	return movementMap;
}