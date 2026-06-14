#include "model/client/ClientRepository.h"
#include "model/core/Exceptions.h"
#include <algorithm>
#include <sstream>

ClientPtr ClientRepository::get(const std::string& personalID) const {
    auto it = std::find_if(clients.begin(), clients.end(), [&personalID](ClientPtr client) {
        return client->getPersonalId() == personalID;
    });

    if (it != clients.end()) {
        return *it;
    }
    throw ElementNotFoundException("Client not found in repository.");
}

void ClientRepository::add(ClientPtr client) {
    if (client == nullptr) {
        throw std::invalid_argument("Client pointer cannot be null.");
    }
    

    auto it = std::find_if(clients.begin(), clients.end(), [&client](ClientPtr c) {
        return c->getPersonalId() == client->getPersonalId();
    });

    if (it != clients.end()) {
        throw ClientAlreadyExistsException("Cannot add client, it exists");
    }
    
    clients.push_back(client);
}

void ClientRepository::remove(ClientPtr client) {
    if (client == nullptr) {
        throw std::invalid_argument("Client pointer cannot be null.");

    };
    clients.erase(std::remove_if(clients.begin(), clients.end(), [&client](ClientPtr c) {
        return c->getPersonalId() == client->getPersonalId();
    }), clients.end());
}

std::string ClientRepository::report() const {
    std::stringstream ss;
    for (const auto& client : clients) {
        ss << client->getFullInfo() << std::endl;
    }
    return ss.str();
}

int ClientRepository::size() const {
    return clients.size();
}

std::vector<ClientPtr> ClientRepository::findBy(ClientPredicate predicate) const {
    std::vector<ClientPtr> found;
    for (const auto& client : clients) {
        if (predicate(client)) {
            found.push_back(client);
        }
    }
    return found;
}

std::vector<ClientPtr> ClientRepository::findAll() const {
    return clients;
}
