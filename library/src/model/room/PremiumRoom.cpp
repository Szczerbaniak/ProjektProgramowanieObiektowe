#include "model/room/PremiumRoom.h"

PremiumRoom::PremiumRoom(unsigned int roomNumber, double basePrice, double roomSize, unsigned int numberOfBathrooms) 
    : Room(roomNumber, basePrice), roomSize(roomSize), numberOfBathrooms(numberOfBathrooms) {}

double PremiumRoom::getActualRentPrice() const {
    return Room::getActualRentPrice() * 2.0;
}

std::string PremiumRoom::getInfo() const {
    std::stringstream ss;
    ss << Room::getInfo();
    ss << " Wielkosc pokoju: " << roomSize
       << " Ilosc lazienek: " << numberOfBathrooms;
    return ss.str();
}