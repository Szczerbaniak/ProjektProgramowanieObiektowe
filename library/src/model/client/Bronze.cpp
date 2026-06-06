#include "model/client/Bronze.h"

int Bronze::getRequiredRentCount() {
    return 6;
}

double Bronze::applyDiscountPrice(double price) {
    return price * 0.95;
}

std::string Bronze::getInfo() {
    return "Bronze";
}
