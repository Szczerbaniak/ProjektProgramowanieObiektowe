#define BOOST_TEST_MODULE LibraryTests
#define BOOST_TEST_MAIN

#include <boost/test/unit_test.hpp>
#include "model/room/StandardRoom.h"

BOOST_AUTO_TEST_SUITE(StandardRoomTest)

BOOST_AUTO_TEST_CASE(ConstructorInitializesBaseValues) {
    StandardRoom room(101, 120.0, 2);

    BOOST_REQUIRE_EQUAL(room.getRoomNumber(), 101);
    BOOST_REQUIRE_EQUAL(room.getBasePrice(), 120.0);
}

BOOST_AUTO_TEST_CASE(GetActualRentPriceUsesBedCountSurcharge) {
    StandardRoom room(202, 150.0, 3);

    BOOST_REQUIRE_EQUAL(room.getActualRentPrice(), 180.0);
}

BOOST_AUTO_TEST_CASE(GetInfoContainsRoomData) {
    StandardRoom room(303, 99.5, 4);
    std::string info = room.getInfo();

    BOOST_REQUIRE(!info.empty());
    BOOST_REQUIRE_NE(info.find("303"), std::string::npos);
    BOOST_REQUIRE_NE(info.find("99.500000"), std::string::npos);
    BOOST_REQUIRE_NE(info.find("4"), std::string::npos);
}

BOOST_AUTO_TEST_CASE(ZeroBedsDoesNotAddSurcharge) {
    StandardRoom room(404, 200.0, 0);

    BOOST_REQUIRE_EQUAL(room.getActualRentPrice(), 200.0);
}

BOOST_AUTO_TEST_CASE(GetActualRentPriceHandlesFractionalBasePrice) {
    StandardRoom room(505, 99.99, 2);

    BOOST_REQUIRE_CLOSE(room.getActualRentPrice(), 119.99, 0.001);
}

BOOST_AUTO_TEST_CASE(GetActualRentPriceWithManyBeds) {
    StandardRoom room(606, 80.0, 10);

    BOOST_REQUIRE_EQUAL(room.getActualRentPrice(), 180.0);
}

BOOST_AUTO_TEST_CASE(GetInfoContainsStandardTypeAndComputedPrice) {
    StandardRoom room(707, 110.0, 3);
    std::string info = room.getInfo();

    BOOST_REQUIRE_NE(info.find("Typ: Standard"), std::string::npos);
    BOOST_REQUIRE_NE(info.find("Lozka: 3"), std::string::npos);
    BOOST_REQUIRE_NE(info.find("Cena: 140.00"), std::string::npos);
}

BOOST_AUTO_TEST_SUITE_END()