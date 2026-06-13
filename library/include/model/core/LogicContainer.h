#ifndef LOGICCONTAINER_H
#define LOGICCONTAINER_H

#include "model/client/ClientManager.h"
#include "model/room/RoomManager.h"
#include "model/rent/RentManager.h"

/**
    @class LogicContainer
    @brief A facade that holds and provides access to all manager classes.*
    This class acts as a single point of access to the business logic
    of the application.
*/
class LogicContainer {
private:
    ClientManager clientManager;
    RoomManager roomManager;
    RentManager rentManager;

public:
    /**
    @brief Default constructor
    */
  LogicContainer() = default;

    /**
    @brief Get a reference to the ClientManager
    @return ClientManager& A reference to the client manager instance
    */
ClientManager& getClientManager() {
    return clientManager;}

    /**
    @brief Get a reference to the RoomManager
    @return RoomManager& A reference to the room manager instance
    */
RoomManager& getRoomManager() {
    return roomManager;}

    /**
    @brief Get a reference to the RentManager
    @return RentManager& A reference to the rent manager instance*/
RentManager& getRentManager() {
    return rentManager;}
};

#endif //LOGICCONTAINER_H

// #ifndef LOGICCONTAINER_H
// #define LOGICCONTAINER_H

// #include <memory>
// // Musimy dołączyć pełne nagłówki, a nie tylko deklaracje wyprzedzające,
// // ponieważ tworzymy obiekty wewnątrz tego pliku!
// #include "model/client/ClientManager.h"
// #include "model/room/RoomManager.h"
// #include "model/rent/RentManager.h"

// #include "model/client/ClientRepository.h"
// #include "model/room/RoomRepository.h"
// #include "model/rent/RentRepository.h"

// class LogicContainer {
//     private:
//         std::shared_ptr<ClientManager> clientManager;
//         std::shared_ptr<RoomManager> roomManager;
//         std::shared_ptr<RentManager> rentManager;
    
//     public:
//         // Konstruktor zgodny z nowym diagramem PUML - wstrzykujemy gotowe managery
//         LogicContainer(std::shared_ptr<ClientManager> cm, 
//                        std::shared_ptr<RentManager> rem, 
//                        std::shared_ptr<RoomManager> rm)
//             : clientManager(cm), rentManager(rem), roomManager(rm) {}
    
//         ClientManager& getClientManager() { return *clientManager; }
//         RoomManager& getRoomManager() { return *roomManager; }
//         RentManager& getRentManager() { return *rentManager; }
//     };

// #endif // LOGICCONTAINER_H