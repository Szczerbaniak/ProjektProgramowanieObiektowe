#ifndef CLIENTREPOSITORY_H
#define CLIENTREPOSITORY_H

#include "model/client/Client.h"
#include "model/client/typedefs.h"
#include <vector>
#include <string>

/**
 * @class ClientRepository
 * @brief Manages a collection of clients.
 *
 * This class provides operations to add, remove, retrieve, and query clients
 * in the system.
 */
class ClientRepository {
private:
    std::vector<ClientPtr> clients;

public:
    /**
     * @brief Construct a new ClientRepository
     */
    ClientRepository() = default;

    /**
     * @brief Destroy the ClientRepository
     */
    ~ClientRepository() = default;

    /**
     * @brief Get a client by their personal ID.
     * @param personalID The personal ID to search for.
     * @return ClientPtr A pointer to the client if found, nullptr otherwise.
     */
    ClientPtr get(const std::string& personalID) const;

    /**
     * @brief Add a client to the repository.
     * @param client A pointer to the client to add.
     */
    void add(ClientPtr client);

    /**
     * @brief Remove a client from the repository.
     * @param client A pointer to the client to remove.
     */
    void remove(ClientPtr client);

    /**
     * @brief Generate a report of all clients in the repository.
     * @return std::string A string containing information about all clients.
     */
    std::string report() const;

    /**
     * @brief Get the number of clients in the repository.
     * @return int The number of clients.
     */
    int size() const;

    /**
     * @brief Find clients that match a specific predicate.
     * @param predicate The predicate function to evaluate each client against.
     * @return std::vector<ClientPtr> A vector of clients that match the predicate.
     */
    std::vector<ClientPtr> findBy(ClientPredicate predicate) const;

    /**
     * @brief Get all clients in the repository.
     * @return std::vector<ClientPtr> A vector containing all clients.
     */
    std::vector<ClientPtr> findAll() const;
};

#endif //CLIENTREPOSITORY_H
