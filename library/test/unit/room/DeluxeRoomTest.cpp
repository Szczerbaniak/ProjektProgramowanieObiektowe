#include <boost/test/unit_test.hpp>
#include "model/room/DeluxeRoom.h"
#include "model/room/PriceConfig.h"

BOOST_AUTO_TEST_SUITE(DeluxeRoomTest)

BOOST_AUTO_TEST_CASE(ConstructorInitializesBaseValues) {
    // Assumes constructor: DeluxeRoom(roomNumber, basePrice, roomSize, numberOfBathrooms, hasBalcony)
    DeluxeRoom room(101, 250.0, 35.0, 2, false);

    BOOST_REQUIRE_EQUAL(room.getRoomNumber(), 101);
    BOOST_REQUIRE_EQUAL(room.getBasePrice(), 250.0);
}

BOOST_AUTO_TEST_CASE(GetActualRentPriceWithoutBalcony) {
    DeluxeRoom room(202, 150.0, 25.0, 1, false);

    double expected = 150.0 * 2.0;
    BOOST_REQUIRE_CLOSE(room.getActualRentPrice(), expected, 0.001);
}

BOOST_AUTO_TEST_CASE(GetActualRentPriceWithBalconyAddsFee) {
    DeluxeRoom room(303, 180.0, 40.0, 2, true);

    double expected = 180.0 * 2.0 + PriceConfig::BALCONY_FEE;
    BOOST_REQUIRE_CLOSE(room.getActualRentPrice(), expected, 0.001);
}

BOOST_AUTO_TEST_CASE(GetInfoContainsRoomNumberAndComputedPrice) {
    DeluxeRoom room(404, 99.99, 30.0, 1, true);
    std::string info = room.getInfo();

    BOOST_REQUIRE(!info.empty());
    BOOST_REQUIRE_NE(info.find(std::to_string(404)), std::string::npos);
}

BOOST_AUTO_TEST_SUITE_END()
