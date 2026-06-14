#include "model/room/SuperiorRoom.h"
#include "model/room/PriceConfig.h"
#include "model/core/Exceptions.h"
#include <stdexcept>

namespace {
double getViewFeeForType(ViewType viewType) {
    switch (viewType)
    {
    case ViewType::street:
        return 0.0;
    case ViewType::garden:
        return PriceConfig::VIEW_GARDEN_FEE;
    case ViewType::sea:
        return PriceConfig::VIEW_SEA_FEE;
    case ViewType::mountain:
        return PriceConfig::VIEW_MOUNTAIN_FEE;
    default:
        throw UnsupportedViewTypeException("Unsupported view type in SuperiorRoom");
    }
}

std::string getViewNameForType(ViewType viewType) {
    switch (viewType) {
    case ViewType::street:
        return "street";
    case ViewType::garden:
        return "garden";
    case ViewType::sea:
        return "sea";
    case ViewType::mountain:
        return "mountain";
    default:
        throw UnsupportedViewTypeException("Unsupported view type in SuperiorRoom");
    }
}
} 

SuperiorRoom::SuperiorRoom(unsigned int roomNumber, double basePrice, ViewType viewType) 
: Room::Room(roomNumber, basePrice), viewType(viewType) {}


double SuperiorRoom::getActualRentPrice() const {
    const double viewFee = getViewFeeForType(viewType);
    return (Room::getBasePrice() * 1.5) + viewFee;
}

ViewType SuperiorRoom::getViewType() const {
    return viewType;
}

std::string SuperiorRoom::getInfo() const{
    std::stringstream ss;
    ss << Room::getInfo();

    ss << ", widok: " << getViewNameForType(viewType);
    return ss.str();
}