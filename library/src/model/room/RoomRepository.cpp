#include "model/room/RoomRepository.h"
#include "model/room/Room.h"
#include "model/room/RoomPredicate.h"
#include "model/core/Exceptions.h"

#include <sstream>
#include <algorithm>

RoomRepository::RoomPtr RoomRepository::get(unsigned int roomNumber) const {
    for (const auto& room : rooms) {
        if (room && room->getRoomNumber() == roomNumber) return room;
    }
    throw ElementNotFoundException("Room not found.");
    return nullptr;
}

void RoomRepository::add(const RoomPtr& room) {
    if (!room) throw std::invalid_argument("Room pointer cannot be null.");


    auto it = std::find_if(rooms.begin(), rooms.end(), [&room](const RoomPtr& r) {
        return r && r->getRoomNumber() == room->getRoomNumber();
    });

    if (it != rooms.end()) {
        throw RoomAlreadyExistsException("Room already exists");
    }
    
    rooms.push_back(room);

}

void RoomRepository::remove(const Room& room) {
    rooms.erase(std::remove_if(rooms.begin(), rooms.end(), [&](const RoomPtr& roomPtr){
        return roomPtr && roomPtr->getRoomNumber() == room.getRoomNumber();
    }), rooms.end());
}

std::string RoomRepository::report() const {
    std::ostringstream oss;
    oss << "RoomRepository report - total: " << rooms.size() << "\n";
    for (const auto& roomPtr : rooms) {
        if (roomPtr) oss << roomPtr->getInfo() << "\n";
    }
    return oss.str();
}

std::size_t RoomRepository::size() const {
    return rooms.size();
}

std::vector<RoomRepository::RoomPtr> RoomRepository::findBy(const RoomPredicate& predicate) const {
    std::vector<RoomPtr> result;
    for (const auto& roomPtr : rooms) {
        if (roomPtr && predicate(*roomPtr)) result.push_back(roomPtr);
    }
    return result;
}

std::vector<RoomRepository::RoomPtr> RoomRepository::findAll() const {
    return rooms;
}
