#ifndef STANDARDROOM_H
#define STANDARDROOM_H

#include "Room.h"
#include <sstream>
#include <iomanip>

/**
 * @class StandardRoom
 * @brief Basic room type priced by base price and bed surcharge.
 *
 * Standard room adds a fixed surcharge per bed to the room base price.
 */
class StandardRoom : public Room {
    private:
        unsigned int numberOfBeds;

    public:
        /**
         * @brief Construct a StandardRoom.
         * @param roomNumber unique room identifier
         * @param basePrice base price per night
         * @param numOfBeds number of beds in room
         */
        StandardRoom(unsigned int roomNumber, double basePrice, unsigned int numOfBeds);

        /**
         * @brief Calculate actual rent price.
         * @return base price plus bed surcharge
         */
        double getActualRentPrice() const override;

        /**
         * @brief Build room description string.
         * @return descriptive room info
         */
        std::string getInfo() const override;
};

#endif