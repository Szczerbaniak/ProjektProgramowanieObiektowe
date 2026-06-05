#include "model/client/Gold.h"

int Gold::getRequiredRentCount() {
    return 21;
}

double Gold::applyDiscountPrice(double price) {
    return price * 0.85;
}

std::string Gold::getInfo() {
    return "Gold";
}
