#include "model/rent/RentRepository.h"
#include "model/core/Exceptions.h"
#include <algorithm>
#include <sstream>

RentPtr RentRepository::get(unsigned int id) const {
    auto it = std::find_if(rents.begin(), rents.end(), [id](RentPtr rent) {
        return rent->getId() == id;
    });

    if (it != rents.end()) {
        return *it;
    }
    throw ElementNotFoundException("Rent not found in repository.");
}

void RentRepository::add(RentPtr rent) {
    if (rent == nullptr) {
        throw std::invalid_argument("Rent pointer cannot be null.");
    }

    auto it = std::find_if(rents.begin(), rents.end(), [&rent](RentPtr r) {
        return r->getId() == rent->getId();
    });

    if (it != rents.end()) {
        throw HotelException("Cannot add rent, it already exists"); 
    }
    rents.push_back(rent);
}

void RentRepository::remove(RentPtr rent) {
    if (rent == nullptr) {
        throw std::invalid_argument("Rent pointer cannot be null.");
    }
    rents.erase(std::remove_if(rents.begin(), rents.end(), [&rent](RentPtr r) {
        return r->getId() == rent->getId();
    }), rents.end());
}

std::string RentRepository::report() const {
    std::stringstream ss;
    for (const auto& rent : rents) {
        ss << rent->getInfo() << "\n---\n";
    }
    return ss.str();
}

int RentRepository::size() const {
    return rents.size();
}

std::vector<RentPtr> RentRepository::findBy(RentPredicate predicate) const {
    std::vector<RentPtr> found;
    for (const auto& rent : rents) {
        if (predicate(rent)) {
            found.push_back(rent);
        }
    }
    return found;
}

std::vector<RentPtr> RentRepository::findAll() const {
    return rents;
}
