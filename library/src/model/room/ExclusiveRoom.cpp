#include "model/room/ExclusiveRoom.h"
#include "model/room/PriceConfig.h"


ExclusiveRoom::ExclusiveRoom(unsigned int roomNumber, double basePrice, double roomSize, unsigned int numberOfBathrooms, bool hasJaccuzzi, bool butlerService)
    : PremiumRoom(roomNumber, basePrice, roomSize, numberOfBathrooms), hasJaccuzzi(hasJaccuzzi), butlerService(butlerService) {}

double ExclusiveRoom::getActualRentPrice() const{
    return PremiumRoom::getActualRentPrice() + (hasJaccuzzi ? PriceConfig::JACUZZI_FEE : 0) +
    (butlerService ? PriceConfig::BUTLER_FEE : 0);
}

std::string ExclusiveRoom::getInfo() const {
    std::stringstream ss;
    ss << PremiumRoom::getInfo();
    ss << hasJaccuzzi ? "" : " nie ";
    ss << " posiada jaccuzzi";
    ss << butlerService ? "" : " nie ";
    ss << " posiada serwisu";
    return ss.str();
}