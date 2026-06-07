#ifndef RENT_TYPEDEFS_H
#define RENT_TYPEDEFS_H

#include <memory>
#include <functional>

class Rent;

using RentPtr = std::shared_ptr<Rent>;
using RentPredicate = std::function<bool(const RentPtr&)>;

#endif //RENT_TYPEDEFS_H
