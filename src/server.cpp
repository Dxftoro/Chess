#include "server.h"
#include "packet_types.h"

Server::Server(Network& _network, const std::string& ip, int port) 
:	network(_network) {
	network.host(ip, port);
}

Server::~Server() {

}

void Server::poll() {
	network.poll();

	network.getMessageBuffer()->each([this](const NetworkMessage& message) {

	});
}

void Server::onConnection(Network* network, NetworkPeer peer) {

}

void Server::onDisconnection(Network* network, NetworkPeer peer) {

}