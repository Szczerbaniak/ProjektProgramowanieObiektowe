//
// Created by Administrator on 28.05.2026.
//

#ifndef LIBRARY_CLIENTTYPE_H
#define LIBRARY_CLIENTTYPE_H

#include <string>

/**
 * @class ClientType
 * @brief An abstract base class for different client types.
 *
 * This class defines the interface for client types, which includes methods
 * for getting the required rent count for a certain type, applying a discount,
 * and getting information about the type.
 */
class ClientType {
public:
    /**
     * @brief Default constructor for ClientType.
     */
    ClientType() = default;

    /**
     * @brief Virtual destructor for ClientType.
     */
    virtual ~ClientType() = default;

    /**
     * @brief Get the required number of rents for this client type.
     * @return int The required number of rents.
     */
    virtual int getRequiredRentCount() = 0;

    /**
     * @brief Apply a discount to a given price.
     * @param price The original price.
     * @return double The price after applying the discount.
     */
    virtual double applyDiscountPrice(double price) = 0;

    /**
     * @brief Get information about the client type.
     * @return std::string Information about the client type.
     */
    virtual std::string getInfo() = 0;

};

#endif //LIBRARY_CLIENTTYPE_H