#include "model/room/RoomManager.h"
#include "model/room/RoomRepository.h"
#include "model/room/Room.h"
#include "model/room/StandardRoom.h"
#include "model/room/RoomPredicate.h"
#include "model/core/Exceptions.h"

#include <memory>
#include <algorithm>

RoomManager::RoomManager()
    : repository(RoomRepository()) {}

RoomManager::RoomManager(RoomRepository repo)
    : repository(std::move(repo)) {}

RoomManager::RoomPtr RoomManager::getRoom(unsigned int roomNumber) const {
    return repository.get(roomNumber);
}

RoomManager::RoomPtr RoomManager::registerRoom(unsigned int roomNumber, double basePrice) {
    auto rooms = findAllRooms();
    auto it = std::find_if(rooms.begin(), rooms.end(), [roomNumber](RoomPtr r) { 
        return r && r->getRoomNumber() == roomNumber; 
    });

    if (it != rooms.end()) {
        throw RoomAlreadyExistsException("Room already exists");
    }

    auto room = std::make_shared<StandardRoom>(roomNumber, basePrice, 1);
    repository.add(room);
    return room;
}

void RoomManager::unregisterRoom(unsigned int roomNumber) {
    auto room = repository.get(roomNumber);
    if (room) {
        repository.remove(*room); 
    } else {
        throw ElementNotFoundException("Room not found in repository");
    }
}

std::vector<RoomManager::RoomPtr> RoomManager::findRooms(const RoomPredicate& predicate) const {
    return repository.findBy(predicate);
}

std::vector<RoomManager::RoomPtr> RoomManager::findAllRooms() const {
    return repository.findAll();
}