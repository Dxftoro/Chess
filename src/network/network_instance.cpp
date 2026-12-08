#include "network_instance.h"
#include <enet/enet.h>

NetworkPeer::NetworkPeer(ENetPeer* peer) { this->instance = peer; }
void NetworkPeer::setData(void* data) { this->instance->data = data; }
void* NetworkPeer::getData() const { return this->instance->data; }

NetworkHost::NetworkHost(ENetHost* host) { this->instance = host; }

NetworkPacket::NetworkPacket(ENetPacket* packet) { this->instance = packet; }
void* NetworkPacket::getData() const { return this->instance->data; }
size_t NetworkPacket::getDataSize() const { return this->instance->dataLength; }
PacketType NetworkPacket::getDataType() const { return (PacketType)((uint8_t*)this->instance->data)[0]; }