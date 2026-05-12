#include "model/room/Room.h"

Room::Room(unsigned int number, double price) 
    : roomNumber(number), basePrice(price) {}

double Room::getActualRentPrice() const {
    return basePrice;
}

std::string Room::getInfo() const {
    return "Pokój nr: " + std::to_string(roomNumber) + 
            ", Cena bazowa: " + std::to_string(basePrice);
}

unsigned int Room::getRoomNumber() const {
    return roomNumber;
}

double Room::getBasePrice() const {
    return basePrice;
}