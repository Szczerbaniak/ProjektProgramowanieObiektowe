#include "model/room/ExclusiveRoom.h"
#include "model/room/PriceConfig.h"


ExclusiveRoom::ExclusiveRoom(unsigned int roomNumber, double basePrice, double roomSize, unsigned int numberOfBathrooms, bool hasJaccuzzi, bool butlerService)
    : PremiumRoom(roomNumber, basePrice, roomSize, numberOfBathrooms), hasJaccuzzi(hasJaccuzzi), butlerService(butlerService) {}

double ExclusiveRoom::getActualRentPrice() const{
    return PremiumRoom::getActualRentPrice() + (hasJaccuzzi ? PriceConfig::JACUZZI_FEE : 0) +
    (butlerService ? PriceConfig::BUTLER_FEE : 0);
}

bool ExclusiveRoom::getHasJaccuzzi() const {
    return hasJaccuzzi;
}

bool ExclusiveRoom::getButlerService() const {
    return butlerService;
}

std::string ExclusiveRoom::getInfo() const {
    std::stringstream ss;
    ss << PremiumRoom::getInfo();
    ss << (hasJaccuzzi ? " posiada " : " nie posiada ") << "jaccuzzi, ";
    ss << (butlerService ? " posiada " : " nie posiada ") << "butler service";
    
    return ss.str();
}