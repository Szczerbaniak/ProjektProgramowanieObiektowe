#ifndef TYPEDEFS_H
#define TYPEDEFS_H

#include <memory>
#include <functional>

// Forward declaration to avoid circular dependencies
class Client;

// Define a smart pointer for Client
using ClientPtr = std::shared_ptr<Client>;

// Define a predicate function for Client
using ClientPredicate = std::function<bool(ClientPtr)>;

#endif //TYPEDEFS_H
