#ifndef BRONZE_H
#define BRONZE_H

#include "ClientType.h"

/**
 * @class Bronze
 * @brief Represents a bronze client type with a 5% discount.
 */
class Bronze : public ClientType {
public:
    /**
     * @brief Default constructor for Bronze client type.
     */
    Bronze() = default;

    /**
     * @brief Default destructor for Bronze client type.
     */
    ~Bronze() override = default;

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

#endif //BRONZE_H