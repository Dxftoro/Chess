#pragma once

#include "network/network.h"
#include "common/chess_processor.h"
#include "client_data.h"
#include <string>
#include <functional>

class Server {
private:
	Network& network;
	ClientPool clients;
	ChessProcessor chessProcessor;
	bool hasBlack, hasWhite;

	void onConnection(Network* network, NetworkPeer peer);
	void onDisconnection(Network* network, NetworkPeer peer);

public:
	Server(Network& network, const std::string& ip, int port);
	~Server();

	void poll();
};