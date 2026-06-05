#ifndef NORMAL_H
#define NORMAL_H

#include "ClientType.h"

/**
 * @class Normal
 * @brief Represents a normal client type with no discount.
 */
class Normal : public ClientType {
public:
    /**
     * @brief Default constructor for Normal client type.
     */
    Normal() = default;

    /**
     * @brief Default destructor for Normal client type.
     */
    ~Normal() override = default;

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

#endif //NORMAL_H