#ifndef ROOMREPOSITORY_H
#define ROOMREPOSITORY_H

#include <memory>
#include <vector>
#include <string>

class Room;
class RoomPredicate;

class RoomRepository {
public:
    using RoomPtr = std::shared_ptr<Room>;

    RoomRepository() = default;
    ~RoomRepository() = default;

    RoomPtr get(unsigned int roomNumber) const;
    void add(const RoomPtr& room);
    void remove(const Room& room);
    std::string report() const;
    std::size_t size() const;
    std::vector<RoomPtr> findBy(const RoomPredicate& predicate) const;
    std::vector<RoomPtr> findAll() const;

private:
    std::vector<RoomPtr> rooms;
};

#endif
