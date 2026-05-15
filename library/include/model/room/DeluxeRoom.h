#ifndef DELUXEROOM_H
#define DELUXEROOM_H

#include "PremiumRoom.h"
#include <sstream>
#include <iomanip>

/**
 * @class DeluxeRoom
 * @brief Premium room type that may include a balcony.
 *
 * `DeluxeRoom` extends `PremiumRoom` by adding an optional balcony feature.
 * If the room has a balcony, a fixed balcony fee from `PriceConfig` is added
 * to the premium price calculation.
 */
class DeluxeRoom : public PremiumRoom {
private:
    bool hasBalcony;

public:
    /**
     * @brief Construct a new DeluxeRoom
     * @param roomNumber unique identifier for the room
     * @param basePrice base price per night
     * @param roomSize size of the room in square meters
     * @param numberOfBathrooms number of bathrooms in the room
     * @param hasBalcony whether the room has a balcony
     */
    DeluxeRoom(unsigned int roomNumber, double basePrice, double roomSize, unsigned int numberOfBathrooms, bool hasBalcony);

    /**
     * @brief Get the actual rental price for this deluxe room.
     *
     * Price is computed as the `PremiumRoom` price (2x base price) plus the
     * balcony fee from `PriceConfig` when `hasBalcony` is true.
     * @return double computed rental price
     */
    double getActualRentPrice() const override;

    /**
     * @brief Check whether room has a balcony.
     * @return true when room has balcony
     */
    bool getHasBalcony() const;

    /**
     * @brief Get descriptive information about the room.
     *
     * Returns a string containing base room info (from `PremiumRoom`), the
     * type (`Deluxe`) and balcony presence.
     * @return std::string descriptive room information
     */
    std::string getInfo() const override;
};

#endif