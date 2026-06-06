#include "model/client/Silver.h"

int Silver::getRequiredRentCount() {
    return 11;
}

double Silver::applyDiscountPrice(double price) {
    return price * 0.90;
}

std::string Silver::getInfo() {
    return "Silver";
}
