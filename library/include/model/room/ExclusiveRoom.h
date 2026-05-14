#ifndef EXCLUSIVEROOM_H
#define EXCLUSIVEROOM_H

#include "PremiumRoom.h"
#include <sstream>
#include <iomanip>

class ExclusiveRoom : public PremiumRoom {
private:
    bool hasJaccuzzi;
    bool butlerService;

public:
    ExclusiveRoom(unsigned int roomNumber, double basePrice, double roomSize, unsigned int numberOfBathrooms, bool hasJaccuzzi, bool butlerService);

    /**
     * @brief Get the actual rental price for this room.
     *
     * Price is computed as the `PremiumRoom` price (2x base price) plus the
     * jaccuzzi and butler service from `PriceConfig` when they are true is true.
     * @return double computed rental price
     */
    double getActualRentPrice() const override;

    /**
     * @brief Get descriptive information about the room.
     *
     * Returns a string containing base room info (from `PremiumRoom`), the
     * type (`Exclusive`), jaccuzzi and butler presence 
     * @return std::string descriptive room information
     */
    std::string getInfo() const override;
};

#endif