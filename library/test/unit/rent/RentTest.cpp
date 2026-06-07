#include <boost/test/unit_test.hpp>
#include "model/rent/Rent.h"
#include "model/client/Client.h"
#include "model/room/StandardRoom.h"
#include "model/client/Normal.h"
#include "model/client/typedefs.h"
#include "model/room/Types.h"
#include <memory>

struct TestRent {
    ClientPtr testClient;
    std::shared_ptr<Room> testRoom;
    boost::posix_time::ptime startTime;

    TestRent() {
        auto address = std::make_shared<Address>("Test", "Test", "12-345");
        testClient = std::make_shared<Client>("12345", "Test", "Client", *address, 0, std::make_shared<Normal>());
        testRoom = std::make_shared<StandardRoom>(101, 100.0, 2);
        startTime = boost::posix_time::second_clock::local_time();
    }
};

BOOST_FIXTURE_TEST_SUITE(RentSuite, TestRent)

BOOST_AUTO_TEST_CASE(ConstructorInitializesCorrectly) {
    Rent rent(1, testClient, testRoom, startTime);

    BOOST_REQUIRE_EQUAL(rent.getId(), 1);
    BOOST_REQUIRE_EQUAL(rent.getClient(), testClient);
    BOOST_REQUIRE_EQUAL(rent.getRoom(), testRoom);
    BOOST_REQUIRE_EQUAL(rent.getBeginTime(), startTime);
    BOOST_REQUIRE(rent.getEndTime().is_not_a_date_time());
    BOOST_REQUIRE_EQUAL(rent.getStatus(), RentStatus::Active);
}

BOOST_AUTO_TEST_CASE(EndRentCalculatesPriceAndChangesStatus) {
    Rent rent(1, testClient, testRoom, startTime);


    boost::posix_time::ptime endTime = startTime + boost::posix_time::hours(48);
    rent.endRent(endTime);

    BOOST_REQUIRE_EQUAL(rent.getStatus(), RentStatus::Finished);
    BOOST_REQUIRE_EQUAL(rent.getEndTime(), endTime);


    BOOST_REQUIRE_CLOSE(rent.getRentCost(), 240.0, 0.001);
}

BOOST_AUTO_TEST_CASE(RentCostForPartialDayIsRoundedUp) {
    Rent rent(1, testClient, testRoom, startTime);


    boost::posix_time::ptime endTime = startTime + boost::posix_time::hours(25);
    rent.endRent(endTime);


    BOOST_REQUIRE_CLOSE(rent.getRentCost(), 240.0, 0.001);
}

BOOST_AUTO_TEST_CASE(RentCostForLessThanOneDayIsOneDay) {
    Rent rent(1, testClient, testRoom, startTime);


    boost::posix_time::ptime endTime = startTime + boost::posix_time::hours(5);
    rent.endRent(endTime);


    BOOST_REQUIRE_CLOSE(rent.getRentCost(), 120.0, 0.001);
}

BOOST_AUTO_TEST_SUITE_END()