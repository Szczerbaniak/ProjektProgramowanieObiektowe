#include "model/room/RoomManager.h"
#include "model/room/RoomRepository.h"
#include "model/room/Room.h"
#include "model/room/StandardRoom.h"
#include "model/room/RoomPredicate.h"

#include <memory>

RoomManager::RoomManager()
    : repository(RoomRepository()) {}

RoomManager::RoomManager(RoomRepository repo)
    : repository(std::move(repo)) {}

RoomManager::RoomPtr RoomManager::getRoom(unsigned int roomNumber) const {
    return repository.get(roomNumber);
}

RoomManager::RoomPtr RoomManager::registerRoom(unsigned int roomNumber, double basePrice) {
    auto existing = repository.get(roomNumber);
    if (existing) return existing;

    auto room = std::make_shared<StandardRoom>(roomNumber, basePrice, 1);
    repository.add(room);
    return room;
}

void RoomManager::unregisterRoom(unsigned int roomNumber) {
    auto room = repository.get(roomNumber);
    if (room) {
        repository.remove(*room); 
    }
}

std::vector<RoomManager::RoomPtr> RoomManager::findRooms(const RoomPredicate& predicate) const {
    return repository.findBy(predicate);
}

std::vector<RoomManager::RoomPtr> RoomManager::findAllRooms() const {
    return repository.findAll();
}