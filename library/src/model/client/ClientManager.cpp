#include "model/client/ClientManager.h"
#include "model/client/ClientTypePolicy.h"
#include "model/core/Exceptions.h"
#include <algorithm>

ClientManager::ClientManager(ClientRepository repo)
    : clientRepository(std::move(repo)) {}

ClientPtr ClientManager::getClient(const std::string& personalID) const {
    return clientRepository.get(personalID);
}

ClientPtr ClientManager::registerClient(const std::string& personalID, const std::string& firstName, const std::string& lastName, const Address& address, std::shared_ptr<ClientType> clientType) {
    auto clients = clientRepository.findAll();
    auto it = std::find_if(clients.begin(), clients.end(), [&personalID](const ClientPtr& c) {
        return c->getPersonalId() == personalID;
    });

    if (it != clients.end()) {
        throw ClientAlreadyExistsException("Client with ID " + personalID + " already exists.");
    }

    ClientPtr newClient = std::make_shared<Client>(personalID, firstName, lastName, address, 0, clientType);
    clientRepository.add(newClient);
    return newClient;
}

void ClientManager::unregisterClient(const std::string& personalID) {
    ClientPtr client = clientRepository.get(personalID);
    if (client != nullptr) {
        clientRepository.remove(client);
    } else {
        throw ElementNotFoundException(" Client doesnt exist");
    }
}

std::vector<ClientPtr> ClientManager::findClients(ClientPredicate predicate) const {
    return clientRepository.findBy(predicate);
}

std::vector<ClientPtr> ClientManager::findAllClients() const {
    return clientRepository.findAll();
}

void ClientManager::changeClientType(ClientPtr client) {
    if (client == nullptr) {
        throw std::invalid_argument("Client pointer cannot be null.");
    };

    int rentCount = client->getNumberOfRentTimes();
    auto newType = ClientTypePolicy::calculateType(rentCount);
    client->setClientType(newType);
}
