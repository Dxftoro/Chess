#pragma once

#include "network/id_t.h"
#include "network/network_instance.h"
#include "network/rigid_pool.h"
#include "common/enums.h"

constexpr auto CLIENT_POOL_SIZE = 32;

class ClientData {
private:
	NetworkPeer peer;
	id_t id;
	PlayerTeam team;

public:
	ClientData()
		: id(NULL_ID), peer(nullptr), team(PlayerTeam::SPECTATOR) {
	}

	explicit ClientData(NetworkPeer _peer)
		: id(NULL_ID), peer(_peer), team(PlayerTeam::SPECTATOR) {
	}

	void setId(id_t id) { this->id = id; }
	void setPlayerTeam(PlayerTeam team) { this->team = team; }
	void clear();

	NetworkPeer getPeer() const { return peer; }
	id_t getId() const { return id; }
	PlayerTeam getPlayerTeam() const { return team; }
};

using ClientPool = RigidPool<ClientData, CLIENT_POOL_SIZE>;