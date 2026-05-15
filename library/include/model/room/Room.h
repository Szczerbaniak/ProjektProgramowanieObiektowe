#ifndef ROOM_H
#define ROOM_H

#include <string>

/** 
 * Abstract base class for all room types in the hotel.
 * Defines the interface for room pricing and information.
 */
class Room {
protected:
    unsigned int roomNumber;
    double basePrice;

    /**
     * Protected constructor - Room is abstract and should not be instantiated directly.
     * @param roomNumber unique identifier for the room
     * @param basePrice base price per night for the room
     */
    Room(unsigned int roomNumber, double basePrice);

public:
    virtual ~Room() = default;

    /**
     * Get the actual rental price for this room.
     * Price calculation depends on room type and may include additional fees.
     * @return actual rental price
     */
    virtual double getActualRentPrice() const;

    /**
     * Get information about this room.
     * @return string describing the room details
     */
    virtual std::string getInfo() const;

    /**
     * Get room number identifier.
     * @return room number
     */
    unsigned int getRoomNumber() const;

    /**
     * Get room base price before surcharges.
     * @return base price
     */
    double getBasePrice() const;
};

#endif
