#ifndef GOLD_H
#define GOLD_H

#include "ClientType.h"

/**
 * @class Gold
 * @brief Represents a gold client type with a 15% discount.
 */
class Gold : public ClientType {
public:
    /**
     * @brief Default constructor for Gold client type.
     */
    Gold() = default;

    /**
     * @brief Default destructor for Gold client type.
     */
    ~Gold() override = default;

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

#endif //GOLD_H