#ifndef RENTMANAGER_H
#define RENTMANAGER_H

#include "model/rent/Rent.h"
#include "model/rent/RentRepository.h"
#include "model/rent/typedefs.h"
#include "model/client/Client.h"
#include "model/room/Room.h"
#include <vector>
#include <memory>

/**
 * @class RentManager
 * @brief Manages business logic related to room rentals.
 *
 * This class handles starting and ending rents, checking room availability,
 * and querying rent history for clients and rooms.
 */
class RentManager {
private:
    RentRepository rentRepository;
    // std::shared_ptr<RoomRepository> rentRepository;

    unsigned int nextRentId = 1;

public:
    /**
     * @brief Default constructor
     */
    RentManager() = default;
    explicit RentManager(RentRepository repo);


    /**
     * @brief Default destructor
     */
    ~RentManager() = default;

    /**
     * @brief Retrieves all rents associated with a specific client.
     * @param client Pointer to the client.
     * @return std::vector<RentPtr> List of client's rents.
     */
    std::vector<RentPtr> getClientRents(std::shared_ptr<Client> client) const;

    /**
     * @brief Retrieves the active rent for a specific room, if any.
     * @param room Pointer to the room.
     * @return RentPtr The active rent, or nullptr if the room is not currently rented.
     */
    RentPtr getRoomRent(std::shared_ptr<Room> room) const;

    /**
     * @brief Finds rents matching a specific condition.
     * @param predicate The condition to evaluate rents against.
     * @return std::vector<RentPtr> A list of matching rents.
     */
    std::vector<RentPtr> findRents(RentPredicate predicate) const;

    /**
     * @brief Retrieves all rents in the system.
     * @return std::vector<RentPtr> A list of all rents.
     */
    std::vector<RentPtr> findAllRents() const;

    /**
     * @brief Calculates the total cost of all active rents for a given client.
     * @param client Pointer to the client.
     * @return double The total balance (cost of active rents).
     */
    double checkClientRentBalance(std::shared_ptr<Client> client) const;

    /**
     * @brief Starts a new rent for a client and a room.
     * @param client Pointer to the client.
     * @param room Pointer to the room.
     * @param beginTime The starting time of the rent.
     * @return RentPtr Pointer to the newly created rent, or nullptr if the room is already rented.
     */
    RentPtr rentRoom(std::shared_ptr<Client> client, std::shared_ptr<Room> room, boost::posix_time::ptime beginTime);

    /**
     * @brief Ends the active rent for a given room.
     * @param room Pointer to the room being returned.
     * @param endTime The time the rent was completed.
     */
    void returnRoom(std::shared_ptr<Room> room, boost::posix_time::ptime endTime);
};

#endif //RENTMANAGER_H
