#include "model/room/StandardRoom.h"

StandardRoom::StandardRoom(unsigned int roomNumber, double basePrice, unsigned int numOfBeds) : Room(roomNumber, basePrice), numberOfBeds(numOfBeds) {}

double StandardRoom::getActualRentPrice() const {
    return Room::getActualRentPrice() + (numberOfBeds * 10);
}

std::string StandardRoom::getInfo() const {
    std::stringstream ss;
    ss << Room::getInfo();

    ss << " Typ: Standard, "
    << "Lozka: " << numberOfBeds << ", "
    << "Cena: " << std::fixed << std::setprecision(2) << getActualRentPrice();
    return ss.str();
}