#ifndef PLATINUM_H
#define PLATINUM_H

#include "ClientType.h"

/**
 * @class Platinum
 * @brief Represents a platinum client type with a 20% discount.
 */
class Platinum : public ClientType {
public:
   /**
    * @brief Default constructor for Platinum client type.
    */
   Platinum() = default;

    /**
     * @brief Default destructor for Platinum client type.
     */
    ~Platinum() override = default;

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

#endif //PLATINUM_H