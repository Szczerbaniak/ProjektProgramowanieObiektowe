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

BOOST_AUTO_TEST_CASE(GetHasBalconyReturnsConstructorFlag) {
    DeluxeRoom withBalcony(405, 120.0, 24.0, 1, true);
    DeluxeRoom withoutBalcony(406, 120.0, 24.0, 1, false);

    BOOST_REQUIRE_EQUAL(withBalcony.getHasBalcony(), true);
    BOOST_REQUIRE_EQUAL(withoutBalcony.getHasBalcony(), false);
}

// Edge case tests
BOOST_AUTO_TEST_CASE(EdgeCase_VerySmallRoomSize) {
    DeluxeRoom room(505, 200.0, 0.1, 1, false);

    double expected = 200.0 * 2.0;
    BOOST_REQUIRE_CLOSE(room.getActualRentPrice(), expected, 0.001);
}

BOOST_AUTO_TEST_CASE(EdgeCase_VeryLargeRoomSize) {
    DeluxeRoom room(606, 300.0, 500.0, 5, false);

    double expected = 300.0 * 2.0;
    BOOST_REQUIRE_CLOSE(room.getActualRentPrice(), expected, 0.001);
}

BOOST_AUTO_TEST_CASE(EdgeCase_LargePriceWithBalcony) {
    DeluxeRoom room(707, 5000.0, 100.0, 4, true);

    double expected = 5000.0 * 2.0 + PriceConfig::BALCONY_FEE;
    BOOST_REQUIRE_CLOSE(room.getActualRentPrice(), expected, 0.001);
}

BOOST_AUTO_TEST_CASE(EdgeCase_ZeroBathrooms) {
    DeluxeRoom room(808, 150.0, 25.0, 0, true);

    double expected = 150.0 * 2.0 + PriceConfig::BALCONY_FEE;
    BOOST_REQUIRE_CLOSE(room.getActualRentPrice(), expected, 0.001);
}

BOOST_AUTO_TEST_CASE(EdgeCase_MinimalPriceWithBalcony) {
    DeluxeRoom room(909, 0.01, 10.0, 1, true);

    double expected = 0.01 * 2.0 + PriceConfig::BALCONY_FEE;
    BOOST_REQUIRE_CLOSE(room.getActualRentPrice(), expected, 0.001);
}

BOOST_AUTO_TEST_SUITE_END()
