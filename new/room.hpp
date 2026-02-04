#pragma once
#include <string>
#include <stdexcept>
#include <functional>

struct Room {
    int id;
    int capacity;
    int cost;
    
    Room() : id(0), capacity(0), cost(0) {}

    Room(int id_, int cap, int c) : id(id_), capacity(cap), cost(c) {}
    bool operator==(const Room& other) const {
        return id == other.id && 
            capacity == other.capacity && 
            cost == other.cost;
    }

    bool operator<(const Room& other) const {
        return cost < other.cost;
    }
};

inline int proj_room_id(const Room& r) {
    return r.id;
}

inline int proj_room_capacity(const Room& r) {
    return r.capacity;
}

inline int proj_room_cost(const Room& r) {
    return r.cost;
}

inline int (*room_projector_from_attr(const std::string& attr))(const Room&) {
    if (attr == "id")        return &proj_room_id;
    if (attr == "capacity")  return &proj_room_capacity;
    if (attr == "cost")      return &proj_room_cost;
    throw std::invalid_argument("Unknown Room attribute: " + attr);
}

namespace std {
    template<>
    struct hash<Room> {
        size_t operator()(const Room& room) const {
            return std::hash<int>{}(room.id);
        }
    };
}