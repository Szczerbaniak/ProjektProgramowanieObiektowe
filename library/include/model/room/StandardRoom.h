#ifndef STANDARDROOM_H
#define STANDARDROOM_H

#include "Room.h"
#include <sstream>
#include <iomanip>


class StandardRoom : public Room {
    private:
        unsigned int numberOfBeds;

    public:
        StandardRoom(unsigned int roomNumber, double basePrice, unsigned int numOfBeds);

        double getActualRentPrice() const override;
        std::string getInfo() const override;
};

#endif