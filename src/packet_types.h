#pragma once

#include "network/packet_base.h"
#include "network/id_t.h"
#include "common/chess_board.h"
#include <visualray/util/lsid.h>

using namespace lsid::literals;

class UnknownPacket : public Packet<"PCT_UNKNOWN"_sid> {
public:
};

class ServerHelloPacket : public Packet<"PCT_SERVER_HELLO"_sid> {
private:
	PlayerTeam team;
	ChessBoard board;

public:
	ServerHelloPacket(PlayerTeam _team, const ChessBoard& _board) : team(_team), board(_board) {}
	ServerHelloPacket() : team(PlayerTeam::SPECTATOR) {}

	PlayerTeam getTeam() const { return team; }
	ChessBoard& getBoard() { return board; }
};

struct StepPoint {
	uint32_t row = 0;
	uint32_t col = 0;
};

class PlayerStepPacket : public Packet<"PCT_PLAYER_STEP"_sid> {
private:
	StepPoint source;
	StepPoint destination;

public:
	PlayerStepPacket(StepPoint _source, StepPoint _destination)
	:	source(_source), destination(_destination) {}
	PlayerStepPacket() {}

	StepPoint getSource() const { return source; }
	StepPoint getDestination() const { return destination; }
};

class StepConfirmedPacket : public Packet<"PCT_PLAYER_STEP"_sid> {
private:
	bool confirmed;

public:
	StepConfirmedPacket(bool _confirmed) : confirmed(_confirmed) {}
	StepConfirmedPacket() : confirmed(false) {}

	bool isConfirmed() const { return confirmed; }
};

class PlayerReady : public Packet<"PCT_PLAYER_READY"_sid> {
private:
};

class PlayerReadyConfirmedPacket : public Packet<"PCT_PLAYER_READY_CONFIRMED"_sid> {
private:
	bool confirmed;

public:
	PlayerReadyConfirmedPacket(bool _confirmed) : confirmed(_confirmed) {}
	PlayerReadyConfirmedPacket() : confirmed(false) {}

	bool isConfirmed() const { return confirmed; }
};

class PlayerConnectedPacket : public Packet<"PCT_PLAYER_CONNECTED"_sid> {
private:
	id_t playerId;
	bool disconnected;

public:
	PlayerConnectedPacket(id_t _playerId, bool _disconnected)
	:	playerId(_playerId), disconnected(_disconnected) {}
	PlayerConnectedPacket() : playerId(NULL_ID), disconnected(false) {}

	id_t getPlayerId() const { return playerId; }
	bool isDisconnected() const { return disconnected; }
};