#pragma once
#include <iostream>
#include <string>

#include "network_instance.h"
#include "network_message.h"

class NetworkMessageBuffer;

class NetworkException : public std::runtime_error {
public:
	using std::runtime_error::runtime_error;
};

class Network {
private:
	NetworkPeer _peer;
	NetworkHost _host;
	NetworkMessageBuffer* messageBuffer;
	bool hosting, connected;

	using ConnectionCallback = void (*)(Network*, NetworkPeer, void* context);
	ConnectionCallback onConnect, onDisconnect;

	Network(const Network&) = delete;
	Network& operator=(const Network&) = delete;

	ENetAddress setupAddress(const std::string& ip, unsigned int port);

public:
	Network();
	~Network();

	void host(const std::string& ip, unsigned int port);
	void connect(const std::string& ip, int port);
	void broadcast(const char* data, size_t size);
	void send(const char* data, size_t size);
	void sendTo(NetworkPeer peer, const char* data, size_t size);
	void disconnect();
	void poll();

	template <PacketOne T>
	void broadcast(const T& data) { broadcast((const char*)&data, sizeof(T)); }

	template <PacketOne T>
	void send(const T& data) { send((const char*)&data, sizeof(T)); }

	template <PacketOne T>
	void sendTo(const NetworkPeer& peer, const T& data) { sendTo(peer, (const char*)&data, sizeof(T)); }

	void setContext(void* context) { messageBuffer->context = context; }
	void onConnectReceived(ConnectionCallback onConnect) { this->onConnect = onConnect; }
	void onDisconnectReceived(ConnectionCallback onDisconnect) { this->onDisconnect = onDisconnect; }

	bool isHosting() const { return hosting; }
	bool isConnected() const { return connected; }
	NetworkMessageBuffer* getMessageBuffer() const { return messageBuffer; }
};