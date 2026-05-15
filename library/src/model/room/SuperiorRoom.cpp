#include "model/room/SuperiorRoom.h"
#include "model/room/PriceConfig.h"

SuperiorRoom::SuperiorRoom(unsigned int roomNumber, double basePrice, ViewType viewType) 
: Room::Room(roomNumber, basePrice), viewType(viewType) {}

double SuperiorRoom::getActualRentPrice() const {
    double viewFee = 0.0;
    switch (viewType)
    {
    case ViewType::street:
        viewFee = 0.0;
        break;

    case ViewType::garden:
        viewFee = PriceConfig::VIEW_GARDEN_FEE;
        break;

    case ViewType::sea:
        viewFee = PriceConfig::VIEW_SEA_FEE;
        break;

    case ViewType::mountain:
        viewFee = PriceConfig::VIEW_MOUNTAIN_FEE;
        break;

    default:
        break;
    }

    return (Room::getBasePrice() * 1.5) + viewFee;
}

std::string SuperiorRoom::getInfo() const{
    std::stringstream ss;
    ss << Room::getInfo();
    
    std::string viewName;
    switch (viewType) {
        case ViewType::street:
            viewName = "street";
            break;
        case ViewType::garden:
            viewName = "garden";
            break;
        case ViewType::sea:
            viewName = "sea";
            break;
        case ViewType::mountain:
            viewName = "mountain";
            break;
        default:
            viewName = "unknown";
            break;
    }
    
    ss << ", widok: " << viewName;
    return ss.str();
}