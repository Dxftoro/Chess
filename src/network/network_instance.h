#pragma once

#include "packet_base.h"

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
	NetworkPeer(ENetPeer* peer);
	void setData(void* data);
	void* getData() const;
};

class NetworkHost : public NetworkInstance<ENetHost> {
public:
	NetworkHost(ENetHost* host);
};

class NetworkPacket : public NetworkInstance<ENetPacket> {
public:
	NetworkPacket(ENetPacket* packet);
	void* getData() const;
	size_t getDataSize() const;
	PacketType getDataType() const;

	template <PacketOne T>
	T* data() const { return (T*)getData(); }
};