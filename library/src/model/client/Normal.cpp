#include "model/client/Normal.h"

int Normal::getRequiredRentCount() {
    return 0;
}

double Normal::applyDiscountPrice(double price) {
    return price;
}

std::string Normal::getInfo() {
    return "Normal";
}
