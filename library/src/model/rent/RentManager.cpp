#include "model/rent/RentManager.h"
#include "model/core/Exceptions.h"
#include <numeric>

RentManager::RentManager(RentRepository repo)
    : rentRepository(std::move(repo)) {}


std::vector<RentPtr> RentManager::getClientRents(std::shared_ptr<Client> client) const {
    if (client == nullptr) return {};
    return rentRepository.findBy([&client](const RentPtr& r) {
        return r->getClient() == client;
    });
}

RentPtr RentManager::getRoomRent(std::shared_ptr<Room> room) const {
    if (room == nullptr) return nullptr;
    auto rents = rentRepository.findBy([&room](const RentPtr& r) {
        return r->getRoom() == room && r->getStatus() == RentStatus::Active;
    });
    return rents.empty() ? nullptr : rents[0];
}

std::vector<RentPtr> RentManager::findRents(RentPredicate predicate) const {
    return rentRepository.findBy(predicate);
}

std::vector<RentPtr> RentManager::findAllRents() const {
    return rentRepository.findAll();
}

double RentManager::checkClientRentBalance(std::shared_ptr<Client> client) const {
    auto clientRents = getClientRents(client);
    return std::accumulate(clientRents.begin(), clientRents.end(), 0.0,
        [](double sum, const RentPtr& rent) {
            if (rent->getStatus() == RentStatus::Active) {
                return sum + rent->getRentCost();
            }
            return sum;
        });
}

RentPtr RentManager::rentRoom(std::shared_ptr<Client> client, std::shared_ptr<Room> room, boost::posix_time::ptime beginTime) {
    if (client == nullptr || room == nullptr) throw std::invalid_argument("Client or Room is null.");;
    if (getRoomRent(room) != nullptr) {
        throw RoomAlreadyRentedException("Cannot rent. Room is already occupied.");; // Pokój jest już wynajęty
    }

    RentPtr newRent = std::make_shared<Rent>(nextRentId++, client, room, beginTime);
    rentRepository.add(newRent);
    return newRent;
}

void RentManager::returnRoom(std::shared_ptr<Room> room, boost::posix_time::ptime endTime) {
    RentPtr rent = getRoomRent(room);
    if (rent == nullptr) {
        throw ElementNotFoundException("No active rent found for this room.");
    }
    rent->endRent(endTime);
    rent->getClient()->incrementRentCount();
}
