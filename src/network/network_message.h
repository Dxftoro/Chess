#pragma once

#include "network_instance.h"

class NetworkMessage {
private:
	NetworkPeer sender;
	NetworkPacket packet;

public:
	NetworkMessage() : sender(nullptr), packet(nullptr) {}
	NetworkMessage(NetworkPeer sender, NetworkPacket packet);
	~NetworkMessage();

	void release();

	NetworkPeer getSender() const { return sender; }
	NetworkPacket getPacket() const { return packet; }
	bool isReleased() const { return !sender.get() && !packet.get(); }
};