#ifndef CLIENTTYPEPOLICY_H
#define CLIENTTYPEPOLICY_H

#include "ClientType.h"
#include <memory>

/**
 * @class ClientTypePolicy
 * @brief A utility class to determine a client's type based on their rent count.
 *
 * This class implements the business logic for promoting clients to different
 * discount tiers.
 */
class ClientTypePolicy {
public:
    /**
     * @brief Calculates the appropriate client type based on the number of rents.
     * @param rentCount The total number of rents a client has made.
     * @return std::shared_ptr<ClientType> A smart pointer to an object of the correct client type.
     */
    static std::shared_ptr<ClientType> calculateType(int rentCount);
};

#endif //CLIENTTYPEPOLICY_H
