#ifndef ROOMMANAGER_H
#define ROOMMANAGER_H

#include <memory>
#include <vector>
#include "Types.h"

class Room;
class RoomRepository;
class RoomPredicate;

class RoomManager {
public:
    using RoomPtr = std::shared_ptr<Room>;

    RoomManager();
    explicit RoomManager(std::shared_ptr<RoomRepository> repo);

    RoomPtr getRoom(unsigned int roomNumber) const;
    RoomPtr registerRoom(unsigned int roomNumber, double basePrice);
    void unregisterRoom(unsigned int roomNumber);
    std::vector<RoomPtr> findRooms(const RoomPredicate& predicate) const;
    std::vector<RoomPtr> findAllRooms() const;

private:
    std::shared_ptr<RoomRepository> repository;
};

#endif
