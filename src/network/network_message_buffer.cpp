#include "network_message_buffer.h"

void NetworkMessageBuffer::each(const std::function<void(const NetworkMessage&)>& func) {
	size_t i = 0;
	for (i = 0; i < size(); i++) {
		func(messages[i]);
		messages[i].release();
	}
}