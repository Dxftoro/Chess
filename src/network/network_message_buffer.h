#pragma once

#include <array>
#include <functional>
#include "network_message.h"

class NetworkMessageBuffer {
	friend class Network;
public:
	static constexpr size_t BUFFER_SIZE = 512;

private:
	size_t _current;
	std::array<NetworkMessage, BUFFER_SIZE> messages;

public:
	NetworkMessageBuffer() : _current(0) {}

	void next() { _current++; }
	void reset() { _current = 0; }
	void push(const NetworkMessage& message) { messages[_current] = message; next(); }

	NetworkMessage& get(size_t index) { return messages[index]; }
	size_t size() const { return _current; }
	inline NetworkMessage& operator[](size_t index) { return get(index); }

	void each(const std::function<void(const NetworkMessage&)>& func);
};