#ifndef SILVER_H
#define SILVER_H

#include "ClientType.h"

/**
 * @class Silver
 * @brief Represents a silver client type with a 10% discount.
 */
class Silver : public ClientType {
public:
    /**
     * @brief Default constructor for Silver client type.
     */
    Silver() = default;

    /**
     * @brief Default destructor for Silver client type.
     */
    ~Silver() override = default;

    /**
     * @brief Get the required number of rents for this client type.
     * @return int The required number of rents.
     */
    int getRequiredRentCount() override;

    /**
     * @brief Apply a discount to a given price.
     * @param price The original price.
     * @return double The price after applying the discount.
     */
    double applyDiscountPrice(double price) override;

    /**
     * @brief Get information about the client type.
     * @return std::string Information about the client type.
     */
    std::string getInfo() override;
};

#endif //SILVER_H