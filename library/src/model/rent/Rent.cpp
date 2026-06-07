#include "model/rent/Rent.h"
#include <sstream>
#include <iomanip>
#include <cmath>

Rent::Rent(unsigned int id, std::shared_ptr<Client> client, std::shared_ptr<Room> room, boost::posix_time::ptime beginTime)
    : id(id), client(client), room(room), beginTime(beginTime), endTime(boost::date_time::not_a_date_time), finalPrice(0.0), status(RentStatus::Active) {}

unsigned int Rent::getId() const { return id; }
std::shared_ptr<Client> Rent::getClient() const { return client; }
std::shared_ptr<Room> Rent::getRoom() const { return room; }
boost::posix_time::ptime Rent::getBeginTime() const { return beginTime; }
boost::posix_time::ptime Rent::getEndTime() const { return endTime; }
RentStatus Rent::getStatus() const { return status; }

double Rent::getRentCost() const {
    if (status == RentStatus::Finished) {
        return finalPrice;
    }

    boost::posix_time::ptime now = boost::posix_time::second_clock::local_time();
    boost::posix_time::time_duration duration = now - beginTime;


    long days = duration.hours() / 24;
    if (duration.hours() % 24 > 0 || duration.minutes() > 0 || duration.seconds() > 0 || days == 0) {
        days++;
    }

    double baseCost = days * room->getActualRentPrice();
    return client->applyDiscountPrice(baseCost);
}

void Rent::endRent(boost::posix_time::ptime endTime) {
    if (status == RentStatus::Finished) return;

    this->endTime = endTime;


    boost::posix_time::time_duration duration = this->endTime - beginTime;
    long days = duration.hours() / 24;
    if (duration.hours() % 24 > 0 || duration.minutes() > 0 || duration.seconds() > 0 || days == 0) {
        days++;
    }

    double baseCost = days * room->getActualRentPrice();
    this->finalPrice = client->applyDiscountPrice(baseCost);
    this->status = RentStatus::Finished;
}

std::string Rent::getInfo() const {
    std::stringstream ss;
    ss << "Rent ID: " << id << ", Status: " << (status == RentStatus::Active ? "Active" : "Finished") << "\n"
       << "Client: " << client->getInfo() << "\n"
       << "Room: " << room->getInfo() << "\n"
       << "Begin: " << boost::posix_time::to_simple_string(beginTime);

    if (status == RentStatus::Finished) {
        ss << "\nEnd: " << boost::posix_time::to_simple_string(endTime)
           << "\nFinal Price: " << std::fixed << std::setprecision(2) << finalPrice;
    }
    return ss.str();
}
