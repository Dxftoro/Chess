#pragma once
#include <stdint.h>
#include <type_traits>

using PacketType = uint32_t;

template <PacketType Type>
class Packet {
protected:
	PacketType type;

public:
	Packet() : type(Type) {}
	PacketType getType() const { return type; }
	static constexpr PacketType sGetType() { return Type; }
};

template <typename T>
concept PacketOne = std::is_base_of_v<Packet<T::sGetType()>, T>;