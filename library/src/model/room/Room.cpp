#include "Room.h"

Room::Room(unsigned int number, double price) 
    : roomNumber(number), basePrice(price) {}

Room::~Room() {}

double Room::getActualRentPrice() const {
    return basePrice;
}

std::string Room::getInfo() const {
    return "Pokój nr: " + std::to_string(roomNumber) + 
            ", Cena bazowa: " + std::to_string(basePrice);
}