#ifndef TYPES_H
#define TYPES_H
#include <memory>
#include <functional>

/**
 * @enum ViewType
 * @brief Available room view categories used by SuperiorRoom.
 */
enum class ViewType
{
    street,
    garden,
    sea,
    mountain
};
class Room;
using RoomPtr = std::shared_ptr<Room>;

#endif