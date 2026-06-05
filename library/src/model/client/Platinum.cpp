#include "model/client/Platinum.h"

int Platinum::getRequiredRentCount() {
    return 41;
}

double Platinum::applyDiscountPrice(double price) {
    return price * 0.80;
}

std::string Platinum::getInfo() {
    return "Platinum";
}
