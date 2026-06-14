#ifndef CLIENTMANAGER_H
#define CLIENTMANAGER_H

#include "model/client/Client.h"
#include "model/client/ClientRepository.h"
#include "model/client/typedefs.h"
#include <string>
#include <vector>
#include <memory>

/**
 * @class ClientManager
 * @brief Manages business logic related to clients.
 *
 * This class serves as a facade for client operations, utilizing ClientRepository
 * for storage and ClientTypePolicy for business rules.
 */
class ClientManager {
private:
    ClientRepository clientRepository;

public:
    /**
     * @brief Default constructor.
     */
    ClientManager() = default;
    explicit ClientManager(ClientRepository repo);


    /**
     * @brief Default destructor.
     */
    ~ClientManager() = default;

    /**
     * @brief Retrieves a client by their personal ID.
     * @param personalID The personal ID to search for.
     * @return ClientPtr A pointer to the client if found, nullptr otherwise.
     */
    ClientPtr getClient(const std::string& personalID) const;

    /**
     * @brief Registers a new client in the system.
     * @param personalID The personal ID of the new client.
     * @param firstName The first name of the client.
     * @param lastName The last name of the client.
     * @param address The address of the client.
     * @param clientType A pointer to the client's initial type.
     * @return ClientPtr A pointer to the newly registered client.
     */
    ClientPtr registerClient(const std::string& personalID, const std::string& firstName, const std::string& lastName, const Address& address, std::shared_ptr<ClientType> clientType);

    /**
     * @brief Unregisters a client from the system by their personal ID.
     * @param personalID The personal ID of the client to remove.
     */
    void unregisterClient(const std::string& personalID);

    /**
     * @brief Finds clients matching a specific condition.
     * @param predicate The condition to evaluate clients against.
     * @return std::vector<ClientPtr> A list of matching clients.
     */
    std::vector<ClientPtr> findClients(ClientPredicate predicate) const;

    /**
     * @brief Retrieves all clients in the system.
     * @return std::vector<ClientPtr> A list of all clients.
     */
    std::vector<ClientPtr> findAllClients() const;

    /**
     * @brief Recalculates and updates the client's type based on their rent count.
     * @param client A pointer to the client whose type should be updated.
     */
    void changeClientType(ClientPtr client);
};

#endif //CLIENTMANAGER_H
