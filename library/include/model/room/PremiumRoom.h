#ifndef PREMIUMROOM_H
#define PREMIUMROOM_H

#include "Room.h"
#include <sstream> // Konieczne do działania stringstream
#include <iomanip> // Opcjonalne: do formatowania np. 2 miejsc po przecinku

/**
 * Abstract base class for premium room types in the hotel.
 * Extends the Room class with additional premium features like room size and bathrooms.
 * Provides pricing calculation with premium surcharge (2x base price).
 */
class PremiumRoom : public Room {
protected:
    double roomSize;
    unsigned int numberOfBathrooms;

    /**
     * Protected constructor - PremiumRoom is abstract and cannot be instantiated directly.
     * Subclasses must provide concrete implementations.
     * @param roomNumber unique identifier for the room
     * @param basePrice base price per night for the room
     * @param roomSize size of the room in square meters
     * @param numberOfBathrooms number of bathrooms in the room
     */
    PremiumRoom(unsigned int roomNumber, double basePrice, double roomSize, unsigned int numberOfBathrooms);
public:

    /**
     * Get the actual rental price for this premium room.
     * Premium rooms have a 2x surcharge applied to the base price.
     * @return actual rental price (base price * 2.0)
     */
    double getActualRentPrice() const override;

    /**
     * Get information about this premium room.
     * @return string containing room details including base info, size and number of bathrooms
     */
    std::string getInfo() const override;
};

#endif