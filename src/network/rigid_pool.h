#pragma once

#include "id_t.h"
#include <array>
#include <queue>

template <typename T, id_t Size>
class RigidPool {
private:
	std::array<T, Size> buffer;
	std::queue<id_t> freeIndicies;

public:
	RigidPool() {
		for (id_t i = 0; i < Size; i++) {
			freeIndicies.push(i);
		}
	}

	const T& add(const T& clientData) {
		id_t index = freeIndicies.front();

		buffer[index] = clientData;
		buffer[index].setId(index);
		freeIndicies.pop();

		return buffer[index];
	}

	T& get(id_t id) { return buffer[id]; }
	
	void remove(id_t id) {
		buffer[id] = ClientData();
		freeIndicies.push(id);
	}

	constexpr id_t capacity() const { return Size; }
	id_t size() const { return Size - freeIndicies.size(); }
	id_t getLastFree() const { return freeIndicies.front(); }

	inline T& operator[](id_t id) { return get(id); }
};