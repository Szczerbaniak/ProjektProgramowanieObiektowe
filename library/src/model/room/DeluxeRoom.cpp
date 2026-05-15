#include "model/room/DeluxeRoom.h"
#include "model/room/PriceConfig.h"

DeluxeRoom::DeluxeRoom(unsigned int roomNumber, double basePrice, double roomSize, unsigned int numberOfBathrooms, bool hasBalcony)
    : PremiumRoom(roomNumber, basePrice,  roomSize, numberOfBathrooms), hasBalcony(hasBalcony) {}

double DeluxeRoom::getActualRentPrice() const {
    return PremiumRoom::getActualRentPrice() + (hasBalcony ? PriceConfig::BALCONY_FEE : 0);
}

bool DeluxeRoom::getHasBalcony() const {
    return hasBalcony;
}

std::string DeluxeRoom::getInfo() const {
    std::stringstream ss;
    ss << PremiumRoom::getInfo();
    ss << (hasBalcony ? " posiada " : " nie posiada ") << "balkon, ";
    ss << "typ: Deluxe";
    
    return ss.str();
}