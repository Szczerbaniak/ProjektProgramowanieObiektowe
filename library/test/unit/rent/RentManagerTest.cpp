#include <boost/test/unit_test.hpp>
#include "model/rent/RentManager.h"
#include "model/client/Client.h"
#include "model/room/StandardRoom.h"
#include "model/client/Normal.h"
#include "model/client/typedefs.h"
#include "model/room/Types.h"
#include "model/core/Exceptions.h"
#include <memory>

struct TestRentManager {
    RentManager manager;
    ClientPtr client;
    std::shared_ptr<Room> room1;
    std::shared_ptr<Room> room2;
    boost::posix_time::ptime startTime;

    TestRentManager() {
        auto address = std::make_shared<Address>("Test", "Test", "12-345");
        client = std::make_shared<Client>("123", "Test", "Client", *address, 0, std::make_shared<Normal>());
        room1 = std::make_shared<StandardRoom>(101, 100.0, 2);
        room2 = std::make_shared<StandardRoom>(102, 50.0, 1);
        startTime = boost::posix_time::second_clock::local_time();
    }
};

BOOST_FIXTURE_TEST_SUITE(RentManagerSuite, TestRentManager)

BOOST_AUTO_TEST_CASE(RentRoomSuccessfully) {
    RentPtr rent = manager.rentRoom(client, room1, startTime);

    BOOST_REQUIRE(rent != nullptr);
    BOOST_REQUIRE_EQUAL(rent->getClient(), client);
    BOOST_REQUIRE_EQUAL(manager.findAllRents().size(), 1);
}

BOOST_AUTO_TEST_CASE(RentAlreadyRentedRoomFails) {
    manager.rentRoom(client, room1, startTime);
    BOOST_REQUIRE_THROW(manager.rentRoom(client, room1, startTime + boost::posix_time::hours(1)), RoomAlreadyRentedException);

    BOOST_REQUIRE_EQUAL(manager.findAllRents().size(), 1);
}

BOOST_AUTO_TEST_CASE(ReturnRoomEndsRentAndIncrementsClientRentCount) {
    RentPtr rent = manager.rentRoom(client, room1, startTime);
    BOOST_REQUIRE_EQUAL(client->getNumberOfRentTimes(), 0);

    boost::posix_time::ptime endTime = startTime + boost::posix_time::hours(24);
    manager.returnRoom(room1, endTime);

    BOOST_REQUIRE_EQUAL(rent->getStatus(), RentStatus::Finished);
    BOOST_REQUIRE_EQUAL(client->getNumberOfRentTimes(), 1);


    BOOST_REQUIRE(manager.getRoomRent(room1) == nullptr);
}

BOOST_AUTO_TEST_CASE(GetClientRents) {
    manager.rentRoom(client, room1, startTime);

    auto clientRents = manager.getClientRents(client);
    BOOST_REQUIRE_EQUAL(clientRents.size(), 1);
    BOOST_REQUIRE_EQUAL(clientRents[0]->getRoom(), room1);
}

BOOST_AUTO_TEST_CASE(CheckClientRentBalanceWithMultipleRents) {

    manager.rentRoom(client, room1, startTime);
    manager.rentRoom(client, room2, startTime);


    double balance = manager.checkClientRentBalance(client);
    BOOST_REQUIRE_CLOSE(balance, 180.0, 0.001);
}

BOOST_AUTO_TEST_SUITE_END()