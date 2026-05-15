#ifndef SUPERIORROOM_H
#define SUPERIORROOM_H

#include "Room.h"
#include "Types.h"
#include <sstream>
#include <iomanip>

class SuperiorRoom : public Room {
private:
    ViewType viewType;

public:
    SuperiorRoom(unsigned int roomNumber, double basePrice, ViewType viewType);

    double getActualRentPrice() const override;

    std::string getInfo() const override;
};

#endif