#pragma once

#include "packet_base.h"

class UnknownPacket : public Packet<PacketType::UNKNOWN> {
public:
	using Packet<PacketType::UNKNOWN>::Packet;
};