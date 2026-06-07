#ifndef RENTREPOSITORY_H
#define RENTREPOSITORY_H

#include "model/rent/Rent.h"
#include "model/rent/typedefs.h"
#include <vector>
#include <string>

/**
 * @class RentRepository
 * @brief Manages a collection of rental transactions.
 *
 * This class provides operations to add, remove, retrieve, and query
 * rents in the system.
 */
class RentRepository {
private:
    std::vector<RentPtr> rents;

public:
    /**
     * @brief Default constructor
     */
    RentRepository() = default;

    /**
     * @brief Default destructor
     */
    ~RentRepository() = default;

    /**
     * @brief Get a rent by its unique ID
     * @param id The rent ID to search for
     * @return RentPtr Pointer to the rent if found, nullptr otherwise
     */
    RentPtr get(unsigned int id) const;

    /**
     * @brief Add a rent to the repository
     * @param rent Pointer to the rent to add
     */
    void add(RentPtr rent);

    /**
     * @brief Remove a rent from the repository
     * @param rent Pointer to the rent to remove
     */
    void remove(RentPtr rent);

    /**
     * @brief Generate a report of all rents
     * @return std::string A string detailing all rents
     */
    std::string report() const;

    /**
     * @brief Get the total number of rents in the repository
     * @return int The number of rents
     */
    int size() const;

    /**
     * @brief Find rents that match a specific predicate
     * @param predicate The condition to evaluate rents against
     * @return std::vector<RentPtr> A list of matching rents
     */
    std::vector<RentPtr> findBy(RentPredicate predicate) const;

    /**
     * @brief Get all rents in the repository
     * @return std::vector<RentPtr> A list of all rents
     */
    std::vector<RentPtr> findAll() const;
};

#endif //RENTREPOSITORY_H
