#include <boost/test/unit_test.hpp>
#include <memory>

#include "model/rent/typedefs.h" 
#include "model/room/Types.h"
#include "model/room/RoomManager.h" 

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

BOOST_AUTO_TEST_CASE(CompleteRentalFlowIntegrationTest) {
    ClientPtr client = container->getClientManager().registerClient("123456", "Jan", "Kowalski", defaultAddress, defaultType);
    BOOST_REQUIRE(client != nullptr);

    RoomPtr room = container->getRoomManager().registerRoom(101, 150.0);
    BOOST_REQUIRE(room != nullptr);

    RentPtr activeRent = container->getRentManager().getRoomRent(room);
    BOOST_CHECK(activeRent == nullptr);

    boost::posix_time::ptime now = boost::posix_time::second_clock::local_time();
    RentPtr newRent = container->getRentManager().rentRoom(client, room, now);
    BOOST_REQUIRE(newRent != nullptr);

    activeRent = container->getRentManager().getRoomRent(room);
    BOOST_REQUIRE(activeRent != nullptr);
    BOOST_CHECK_EQUAL(activeRent->getClient()->getPersonalId(), "123456");
}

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