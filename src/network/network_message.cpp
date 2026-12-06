#include "network_message.h"
#include <enet/enet.h>

NetworkMessage::NetworkMessage(NetworkPeer _sender, NetworkPacket _packet)
	: sender(_sender), packet(_packet) {
}

NetworkMessage::~NetworkMessage() { /* Just an empty destructor */ }

void NetworkMessage::release() {
	enet_packet_destroy(packet.get());
	packet.invalidate();
	sender.invalidate();
}