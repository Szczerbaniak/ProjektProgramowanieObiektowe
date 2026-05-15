#ifndef SUPERIORROOM_H
#define SUPERIORROOM_H

#include "Room.h"
#include "Types.h"
#include <sstream>
#include <iomanip>

/**
 * @class SuperiorRoom
 * @brief Room type with view-based surcharge.
 *
 * Superior room price equals base price scaled by 1.5 plus a surcharge
 * that depends on the selected view type.
 */
class SuperiorRoom : public Room {
private:
    ViewType viewType;

public:
    /**
     * @brief Construct a SuperiorRoom.
     * @param roomNumber unique room identifier
     * @param basePrice base price per night
     * @param viewType room view category used for surcharge
     */
    SuperiorRoom(unsigned int roomNumber, double basePrice, ViewType viewType);

    /**
     * @brief Calculate actual rent price.
     * @return base price scaled by 1.5 plus view surcharge
     */
    double getActualRentPrice() const override;

    /**
     * @brief Get configured view type.
     * @return room view type
     */
    ViewType getViewType() const;

    /**
     * @brief Build room description string.
     * @return descriptive room info with view name
     */
    std::string getInfo() const override;
};

#endif