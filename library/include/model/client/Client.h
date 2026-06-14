//
// Created by Administrator on 28.05.2026.
//

#ifndef LIBRARY_CLIENT_H
#define LIBRARY_CLIENT_H
#include <string>
#include <memory>
#include "Address.h"
#include "ClientType.h"

/**
 * @class Client
 * @brief Represents a client of the RoomRental service.
 *
 * This class stores all information about a client, including personal data,
 * address, and their current client type, which determines discounts.
 */
class Client {
private:
    std::string personalID;
    std::string firstName;
    std::string lastName;
    Address address;
    int numberOfRentTimes = 0;
    std::shared_ptr<ClientType> clientTypePtr;

public:
    /**
     * @brief Construct a new Client object.
     * @param personal_id The client's unique personal ID.
     * @param first_name The client's first name.
     * @param last_name The client's last name.
     * @param address The client's address.
     * @param number_of_rent_times The initial number of rents.
     * @param client_type_ptr A pointer to the client's type.
     */
    Client(const std::string &personal_id, const std::string &first_name, const std::string &last_name,
        const Address &address, int number_of_rent_times, std::shared_ptr<ClientType> client_type_ptr)
        : personalID(personal_id),
          firstName(first_name),
          lastName(last_name),
          address(address),
          numberOfRentTimes(number_of_rent_times),
          clientTypePtr(client_type_ptr) {
    }

    /**
     * @brief Destroy the Client object.
     */
    ~Client() = default;

    /**
     * @brief Get basic information about the client.
     * @return std::string A string with the client's first name, last name, and personal ID.
     */
    std::string getInfo() const;

    /**
     * @brief Get full information about the client.
     * @return std::string A string with all client details.
     */
    std::string getFullInfo() const;

    /**
     * @brief Set the client's type.
     * @param clientTypePtr A pointer to the new client type.
     */
    void setClientType(std::shared_ptr<ClientType> clientTypePtr);

    /**
     * @brief Get the number of times the client has rented.
     * @return int The number of rents.
     */
    int getNumberOfRentTimes() const;

    /**
     * @brief Increments the number of rents by one.
     */
    void incrementRentCount();

    /**
     * @brief Apply the client's discount to a price.
     * @param price The original price.
     * @return double The price after the discount.
     */
    double applyDiscountPrice(double price);

    /**
     * @brief Get the client's personal ID.
     * @return const std::string& The client's personal ID.
     */
    const std::string &getPersonalId() const {
        return personalID;
    }

    /**
     * @brief Get the client's first name.
     * @return const std::string& The client's first name.
     */
    const std::string &getFirstName() const {
        return firstName;
    }

    /**
     * @brief Get the client's last name.
     * @return const std::string& The client's last name.
     */
    const std::string &getLastName() const {
        return lastName;
    }
};

#endif //LIBRARY_CLIENT_H