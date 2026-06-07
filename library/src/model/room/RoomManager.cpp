#include "model/room/RoomManager.h"
#include "model/room/RoomRepository.h"
#include "model/room/Room.h"
#include "model/room/StandardRoom.h"
#include "model/room/RoomPredicate.h"

#include <memory>

RoomManager::RoomManager()
    : repository(std::make_shared<RoomRepository>()) {}

RoomManager::RoomManager(std::shared_ptr<RoomRepository> repo)
    : repository(std::move(repo)) {}

RoomManager::RoomPtr RoomManager::getRoom(unsigned int roomNumber) const {
    return repository ? repository->get(roomNumber) : nullptr;
}

RoomManager::RoomPtr RoomManager::registerRoom(unsigned int roomNumber, double basePrice) {
    if (!repository) repository = std::make_shared<RoomRepository>();
    auto existing = repository->get(roomNumber);
    if (existing) return existing;

    auto room = std::make_shared<StandardRoom>(roomNumber, basePrice, 1);
    repository->add(room);
    return room;
}

void RoomManager::unregisterRoom(unsigned int roomNumber) {
    if (!repository) return;
    auto room = repository->get(roomNumber);
    if (room) repository->remove(*room);
}

std::vector<RoomManager::RoomPtr> RoomManager::findRooms(const RoomPredicate& predicate) const {
    if (!repository) return {};
    return repository->findBy(predicate);
}

std::vector<RoomManager::RoomPtr> RoomManager::findAllRooms() const {
    if (!repository) return {};
    return repository->findAll();
}
