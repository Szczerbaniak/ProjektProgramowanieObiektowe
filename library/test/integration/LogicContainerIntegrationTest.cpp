#include <boost/test/unit_test.hpp>
#include <memory>

// 1. DOŁĄCZAMY PLIKI Z ALIASAMI (Rozwiązuje błąd: undefined identifier)
#include "model/rent/typedefs.h" 
#include "model/room/Types.h"
// #include "model/room/types.h" 
// Jeśli RoomPtr jest w innym pliku (np. Types.h w folderze room), dołącz go tutaj:
#include "model/room/RoomManager.h" 

// Dołączamy Fasadę i Managery
#include "model/core/LogicContainer.h"
#include "model/client/ClientManager.h"
#include "model/room/RoomManager.h"
#include "model/rent/RentManager.h"
#include "model/client/Normal.h"
#include "model/client/Address.h"

struct LogicContainerIntegrationFixture {
    std::unique_ptr<LogicContainer> container;
    Address defaultAddress;
    std::shared_ptr<ClientType> defaultType;

    LogicContainerIntegrationFixture() 
        : defaultAddress("Piotrkow", "Slowackiego", "97-300"),
          defaultType(std::make_shared<Normal>()) 
    {
        container = std::make_unique<LogicContainer>();
    }
};

BOOST_FIXTURE_TEST_SUITE(LogicContainerIntegrationSuite, LogicContainerIntegrationFixture)

// SCENARIUSZ 1: Pełny proces biznesowy przez Fasadę
BOOST_AUTO_TEST_CASE(CompleteRentalFlowIntegrationTest) {
    // 1. Rejestracja klienta
    ClientPtr client = container->getClientManager().registerClient("123456", "Jan", "Kowalski", defaultAddress, defaultType);
    BOOST_REQUIRE(client != nullptr);

    // 2. Rejestracja pokoju
    RoomPtr room = container->getRoomManager().registerRoom(101, 150.0);
    BOOST_REQUIRE(room != nullptr);

    // 3. Sprawdzenie, czy pokój jest wolny
    RentPtr activeRent = container->getRentManager().getRoomRent(room);
    BOOST_CHECK(activeRent == nullptr);

    // 4. Dokonanie procesu wypożyczenia pokoju
    boost::posix_time::ptime now = boost::posix_time::second_clock::local_time();
    RentPtr newRent = container->getRentManager().rentRoom(client, room, now);
    BOOST_REQUIRE(newRent != nullptr);

    // 5. Weryfikacja powiązania stanów
    activeRent = container->getRentManager().getRoomRent(room);
    BOOST_REQUIRE(activeRent != nullptr);
    BOOST_CHECK_EQUAL(activeRent->getClient()->getPersonalId(), "123456");
}

// SCENARIUSZ 2: Seria wypożyczeń i weryfikacja historii stanu
BOOST_AUTO_TEST_CASE(ClientRentBalanceAndLimitsIntegrationTest) {
    ClientPtr client = container->getClientManager().registerClient("789101", "Anna", "Nowak", defaultAddress, defaultType);
    
    RoomPtr room1 = container->getRoomManager().registerRoom(201, 100.0);
    RoomPtr room2 = container->getRoomManager().registerRoom(202, 200.0);

    boost::posix_time::ptime now = boost::posix_time::second_clock::local_time();

    BOOST_CHECK_CLOSE(container->getRentManager().checkClientRentBalance(client), 0.0, 0.001);

    container->getRentManager().rentRoom(client, room1, now);
    container->getRentManager().rentRoom(client, room2, now);

    auto clientRents = container->getRentManager().getClientRents(client);
    BOOST_CHECK_EQUAL(clientRents.size(), 2);
}

BOOST_AUTO_TEST_SUITE_END()