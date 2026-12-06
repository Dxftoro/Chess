#pragma once

#include "packet_types.h"

typedef struct _ENetPeer ENetPeer;
typedef struct _ENetHost ENetHost;
typedef struct _ENetPacket ENetPacket;

template <typename ENetT>
class NetworkInstance {
protected:
	ENetT* instance;

public:
	NetworkInstance() : instance(nullptr) {}

	ENetT* get() const { return instance; }
	void invalidate() { this->instance = nullptr; }
	bool isValid() const { return (this->instance != nullptr); }
};

class NetworkPeer : public NetworkInstance<ENetPeer> {
public:
	NetworkPeer(ENetPeer* peer) { this->instance = peer; }

	void setData(void* data) { this->instance->data = data; }
	void* getData() const { return this->instance->data; }
};

class NetworkHost : public NetworkInstance<ENetHost> {
public:
	NetworkHost(ENetHost* host) { this->instance = host; }
};

class NetworkPacket : public NetworkInstance<ENetPacket> {
public:
	NetworkPacket(ENetPacket* packet) { this->instance = packet; }

	void* getData() const { return this->instance->data; }
	size_t getDataSize() const { return this->instance->dataLength; }
	PacketType getDataType() const { return (PacketType)((uint8_t*)this->instance->data)[0]; }

	template <PacketOne T>
	T* data() const { return (T*)getData(); }
};