#include "network.h"
#include "network_instance.h"
#include "network_message_buffer.h"

#include <enet/enet.h>
#include <print>

Network::Network()
	: _peer(nullptr), _host(nullptr),
	onConnect(nullptr), onDisconnect(nullptr),
	hosting(false), connected(false) {

	enet_initialize();
	messageBuffer = new NetworkMessageBuffer();
}

Network::~Network() {
	disconnect();
	if (_host.get()) enet_host_destroy(_host.get());
	enet_deinitialize();
	delete messageBuffer;
}

ENetAddress Network::setupAddress(const std::string& ip, unsigned int port) {
	ENetAddress address;
	enet_address_set_host(&address, ip.c_str());
	address.port = port;
	return address;
}

void Network::host(const std::string& ip, unsigned int port) {
	ENetAddress address = setupAddress(ip, port);

	ENetHost* server = enet_host_create(&address, 32, 1, 0, 0);
	if (!server) {
		throw NetworkException("Host creation error!");
	}

	_host = NetworkHost(server);
	hosting = true;
	connected = true;
}

void Network::connect(const std::string& ip, int port) {
	ENetAddress address = setupAddress(ip, port);

	ENetHost* client = enet_host_create(nullptr, 1, 1, 0, 0);
	if (!client) {
		throw NetworkException("Host creation error!");
	}

	ENetPeer* peer = enet_host_connect(client, &address, 1, 0);
	if (!peer) {
		throw NetworkException("Peer creation error!");
	}

	_host = NetworkHost(client);
	_peer = NetworkPeer(peer);

	ENetEvent event;
	int serviceStatus = enet_host_service(_host.get(), &event, 5000);

	if (serviceStatus <= 0 || event.type != ENET_EVENT_TYPE_CONNECT) {
		throw NetworkException(std::format("Connection to {0}:{1} failed!", ip, port));
	}

	connected = true;
}

void Network::broadcast(const char* data, size_t size) {
	ENetPacket* packet = enet_packet_create(data, size, ENET_PACKET_FLAG_RELIABLE);
	enet_host_broadcast(_host.get(), 0, packet);
}

void Network::send(const char* data, size_t size) {
	ENetPacket* packet = enet_packet_create(data, size, ENET_PACKET_FLAG_RELIABLE);
	enet_peer_send(_peer.get(), 0, packet);
}

void Network::sendTo(NetworkPeer peer, const char* data, size_t size) {
	ENetPacket* packet = enet_packet_create(data, size, ENET_PACKET_FLAG_RELIABLE);
	enet_peer_send(peer.get(), 0, packet);
}

void Network::disconnect() {
	if (!connected || hosting) return;
	ENetEvent event;

	enet_peer_disconnect(_peer.get(), 0);

	while (enet_host_service(_host.get(), &event, 1000) > 0) {
		switch (event.type) {
		case ENET_EVENT_TYPE_RECEIVE:
			enet_packet_destroy(event.packet);
			break;
		case ENET_EVENT_TYPE_DISCONNECT:
			std::println("Disconnection succeeded!");
			break;
		}
	}

	connected = false;
}

void Network::poll() {
	if (!connected) return;

	messageBuffer->reset();
	ENetEvent event;

	if (!_host.get()) {
		std::println("ERROR: _host is NULL!");
		return;
	}

	while (enet_host_service(_host.get(), &event, 0) > 0) {
		switch (event.type) {
		case ENET_EVENT_TYPE_CONNECT:
			if (onConnect) onConnect(this, event.peer, messageBuffer->getContext());
			break;
		case ENET_EVENT_TYPE_RECEIVE:
			messageBuffer->push(NetworkMessage(event.peer, event.packet));
			break;
		case ENET_EVENT_TYPE_DISCONNECT:
			if (onDisconnect) onDisconnect(this, event.peer, messageBuffer->getContext());
			break;
		}
	}
}