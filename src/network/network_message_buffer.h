#pragma once

#include <array>
#include "network_message.h"

class NetworkMessageBuffer {
	friend class Network;
public:
	static constexpr size_t BUFFER_SIZE = 512;

private:
	size_t _current;
	void* context;
	std::array<NetworkMessage, BUFFER_SIZE> messages;

public:
	NetworkMessageBuffer() : _current(0), context(nullptr) {}

	void next() { _current++; }
	void reset() { _current = 0; }
	void push(const NetworkMessage& message) { messages[_current] = message; next(); }

	NetworkMessage& get(size_t index) { return messages[index]; }
	void* getContext() const { return context; }
	size_t size() const { return _current; }
	inline NetworkMessage& operator[](size_t index) { return get(index); }

	template<auto Func> void each();
};

template<auto Func>
void NetworkMessageBuffer::each() {
	size_t i = 0;
	for (i = 0; i < size(); i++) {
		Func(messages[i], context);
		messages[i].release();
	}
}