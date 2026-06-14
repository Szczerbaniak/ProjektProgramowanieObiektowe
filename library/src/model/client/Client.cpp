//
// Created by Administrator on 28.05.2026.
//

#include "../../../include/model/client/Client.h"

std::string Client::getInfo() const {
    return firstName + " " + lastName + " " + personalID;
}

std::string Client::getFullInfo() const {
    return this->getInfo() + " " + address.getCity() + " " + address.getStreet() + " " + address.getPostalCode() + " " + std::to_string(numberOfRentTimes) + " " + clientTypePtr->getInfo();
}

void Client::setClientType(std::shared_ptr<ClientType> clientTypePtr) {
    this->clientTypePtr = clientTypePtr;
}

int Client::getNumberOfRentTimes() const{
    return numberOfRentTimes;
}

void Client::incrementRentCount() {
    numberOfRentTimes++;
}

double Client::applyDiscountPrice(double price) {
    return clientTypePtr->applyDiscountPrice(price);
}
