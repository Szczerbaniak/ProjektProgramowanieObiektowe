//
// Created by Administrator on 28.05.2026.
//

#ifndef PROJEKT_OOP_ADDRESS_H
#define PROJEKT_OOP_ADDRESS_H

#include <string>

/**
 * @class Address
 * @brief Represents a physical address of a client.
 *
 * The `Address` class stores basic location information including the city,
 * street name, and postal code.
 */
class Address {
private:
    std::string city;
    std::string street;
    std::string postalCode;
public:

    /**
     * @brief Construct a new Address
     * @param city name of the city
     * @param street name of the street
     * @param postal_code postal code
     */
    Address(const std::string &city, const std::string &street, const std::string &postal_code)
        : city(city),
          street(street),
          postalCode(postal_code) {
    }


    /**
     * @brief Destroy the Address object
     */
    ~Address() = default;

    /**
     * @brief Get the city name
     * @return std::string the current city
     */
    [[nodiscard]] std::string getCity() const {
        return city;
    }

    /**
     * @brief Get the street name
     * @return std::string the current street
     */
    [[nodiscard]] std::string getStreet() const {
        return street;
    }

    /**
     * @brief Get the postal code
     * @return std::string the current postal code
     */
    [[nodiscard]] std::string getPostalCode() const {
        return postalCode;
    }

};

#endif //PROJEKT_OOP_ADDRESS_H