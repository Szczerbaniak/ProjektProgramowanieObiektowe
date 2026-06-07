#ifndef RENT_H
#define RENT_H

#include "model/client/Client.h"
#include "model/room/Room.h"
#include "model/rent/RentStatus.h"
#include <boost/date_time/posix_time/posix_time.hpp>
#include <memory>
#include <string>

/**
 * @class Rent
 * @brief Represents a rental transaction of a room by a client.
 *
 * This class tracks the rental duration, associated client and room,
 * and calculates the final cost based on the room's price and client's discount.
 */
class Rent {
private:
    unsigned int id;
    std::shared_ptr<Client> client;
    std::shared_ptr<Room> room;
    boost::posix_time::ptime beginTime;
    boost::posix_time::ptime endTime;
    double finalPrice;
    RentStatus status;

public:
    /**
     * @brief Construct a new Rent object
     * @param id Unique identifier for the rent
     * @param client Pointer to the client renting the room
     * @param room Pointer to the room being rented
     * @param beginTime The starting time of the rent
     */
    Rent(unsigned int id, std::shared_ptr<Client> client, std::shared_ptr<Room> room, boost::posix_time::ptime beginTime);

    /**
     * @brief Default destructor
     */
    ~Rent() = default;

    /**
     * @brief Get the unique rent ID
     * @return unsigned int The rent ID
     */
    unsigned int getId() const;

    /**
     * @brief Get the client associated with this rent
     * @return std::shared_ptr<Client> Pointer to the client
     */
    std::shared_ptr<Client> getClient() const;

    /**
     * @brief Get the room associated with this rent
     * @return std::shared_ptr<Room> Pointer to the room
     */
    std::shared_ptr<Room> getRoom() const;

    /**
     * @brief Get the starting time of the rent
     * @return boost::posix_time::ptime The begin time
     */
    boost::posix_time::ptime getBeginTime() const;

    /**
     * @brief Get the ending time of the rent
     * @return boost::posix_time::ptime The end time
     */
    boost::posix_time::ptime getEndTime() const;

    /**
     * @brief Get the current status of the rent
     * @return RentStatus The rent status (Active or Finished)
     */
    RentStatus getStatus() const;

    /**
     * @brief Calculate the cost of the rent
     *
     * If the rent is Finished, returns the stored finalPrice.
     * If Active, calculates the current estimated cost based on elapsed days.
     * @return double The calculated cost
     */
    double getRentCost() const;

    /**
     * @brief End the rent, record the end time, and calculate the final price
     * @param endTime The time the rent was completed
     */
    void endRent(boost::posix_time::ptime endTime);

    /**
     * @brief Get descriptive information about the rent
     * @return std::string Rent details
     */
    std::string getInfo() const;
};

#endif //RENT_H
