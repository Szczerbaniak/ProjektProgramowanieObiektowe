#ifndef EXCLUSIVEROOM_H
#define EXCLUSIVEROOM_H

#include "PremiumRoom.h"
#include <sstream>
#include <iomanip>

/**
 * @class ExclusiveRoom
 * @brief Premium room with optional jacuzzi and butler service.
 */
class ExclusiveRoom : public PremiumRoom {
private:
    bool hasJaccuzzi;
    bool butlerService;

public:
    /**
     * @brief Construct an ExclusiveRoom.
     * @param roomNumber unique room identifier
     * @param basePrice base price per night
     * @param roomSize room size in square meters
     * @param numberOfBathrooms number of bathrooms
     * @param hasJaccuzzi true when jacuzzi is available
     * @param butlerService true when butler service is available
     */
    ExclusiveRoom(unsigned int roomNumber, double basePrice, double roomSize, unsigned int numberOfBathrooms, bool hasJaccuzzi, bool butlerService);

    /**
     * @brief Get the actual rental price for this room.
     *
     * Price is computed as the `PremiumRoom` price (2x base price) plus the
    * jacuzzi and butler service fees from `PriceConfig` when enabled.
     * @return double computed rental price
     */
    double getActualRentPrice() const override;

    /**
    * @brief Check whether room has jacuzzi.
    * @return true when jacuzzi is available
    */
    bool getHasJaccuzzi() const;

    /**
    * @brief Check whether room includes butler service.
    * @return true when butler service is available
    */
    bool getButlerService() const;

    /**
     * @brief Get descriptive information about the room.
     *
     * Returns a string containing base room info (from `PremiumRoom`), the
     * type (`Exclusive`), jacuzzi and butler presence.
     * @return std::string descriptive room information
     */
    std::string getInfo() const override;
};

#endif