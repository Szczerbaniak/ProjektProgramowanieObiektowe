#include <boost/test/unit_test.hpp>
#include "model/room/ExclusiveRoom.h"
#include "model/room/PriceConfig.h"

BOOST_AUTO_TEST_SUITE(ExclusiveRoomTest)

BOOST_AUTO_TEST_CASE(ConstructorInitializesBaseValues) {
    // Assumes constructor: ExclusiveRoom(roomNumber, basePrice, roomSize, numberOfBathrooms, hasJacuzzi, butlerService)
    ExclusiveRoom room(111, 300.0, 45.0, 2, false, false);

    BOOST_REQUIRE_EQUAL(room.getRoomNumber(), 111);
    BOOST_REQUIRE_EQUAL(room.getBasePrice(), 300.0);
}

BOOST_AUTO_TEST_CASE(GetActualRentPriceWithoutExtras) {
    ExclusiveRoom room(222, 200.0, 30.0, 1, false, false);

    double expected = 200.0 * 2.0; 
    BOOST_REQUIRE_CLOSE(room.getActualRentPrice(), expected, 0.001);
}

BOOST_AUTO_TEST_CASE(GetActualRentPriceWithJacuzziAddsFee) {
    ExclusiveRoom room(333, 250.0, 50.0, 2, true, false);

    double expected = 250.0 * 2.0 + PriceConfig::JACUZZI_FEE;
    BOOST_REQUIRE_CLOSE(room.getActualRentPrice(), expected, 0.001);
}

BOOST_AUTO_TEST_CASE(GetActualRentPriceWithButlerAddsFee) {
    ExclusiveRoom room(444, 220.0, 40.0, 1, false, true);

    double expected = 220.0 * 2.0 + PriceConfig::BUTLER_FEE;
    BOOST_REQUIRE_CLOSE(room.getActualRentPrice(), expected, 0.001);
}

BOOST_AUTO_TEST_CASE(GetActualRentPriceWithBothAddsBothFees) {
    ExclusiveRoom room(555, 180.0, 35.0, 1, true, true);

    double expected = 180.0 * 2.0 + PriceConfig::JACUZZI_FEE + PriceConfig::BUTLER_FEE;
    BOOST_REQUIRE_CLOSE(room.getActualRentPrice(), expected, 0.001);
}

BOOST_AUTO_TEST_CASE(GetInfoContainsComputedPriceAndFlags) {
    ExclusiveRoom room(666, 123.45, 28.0, 1, true, false);
    std::string info = room.getInfo();

    BOOST_REQUIRE(!info.empty());
    BOOST_REQUIRE_NE(info.find(std::to_string(666)), std::string::npos);
}

BOOST_AUTO_TEST_CASE(GettersReturnConstructorFlags) {
    ExclusiveRoom roomA(667, 200.0, 30.0, 1, true, false);
    ExclusiveRoom roomB(668, 200.0, 30.0, 1, false, true);

    BOOST_REQUIRE_EQUAL(roomA.getHasJaccuzzi(), true);
    BOOST_REQUIRE_EQUAL(roomA.getButlerService(), false);
    BOOST_REQUIRE_EQUAL(roomB.getHasJaccuzzi(), false);
    BOOST_REQUIRE_EQUAL(roomB.getButlerService(), true);
}

// Edge case tests
BOOST_AUTO_TEST_CASE(EdgeCase_LargePriceWithAllFeatures) {
    ExclusiveRoom room(777, 10000.0, 200.0, 10, true, true);

    double expected = 10000.0 * 2.0 + PriceConfig::JACUZZI_FEE + PriceConfig::BUTLER_FEE;
    BOOST_REQUIRE_CLOSE(room.getActualRentPrice(), expected, 0.001);
}

BOOST_AUTO_TEST_CASE(EdgeCase_MinimalPriceWithAllFeatures) {
    ExclusiveRoom room(888, 0.01, 10.0, 0, true, true);

    double expected = 0.01 * 2.0 + PriceConfig::JACUZZI_FEE + PriceConfig::BUTLER_FEE;
    BOOST_REQUIRE_CLOSE(room.getActualRentPrice(), expected, 0.001);
}

BOOST_AUTO_TEST_CASE(EdgeCase_FractionalPriceWithJacuzziOnly) {
    ExclusiveRoom room(999, 123.456, 35.5, 2, true, false);

    double expected = 123.456 * 2.0 + PriceConfig::JACUZZI_FEE;
    BOOST_REQUIRE_CLOSE(room.getActualRentPrice(), expected, 0.001);
}

BOOST_AUTO_TEST_CASE(EdgeCase_FractionalPriceWithButlerOnly) {
    ExclusiveRoom room(1010, 234.567, 42.0, 3, false, true);

    double expected = 234.567 * 2.0 + PriceConfig::BUTLER_FEE;
    BOOST_REQUIRE_CLOSE(room.getActualRentPrice(), expected, 0.001);
}

BOOST_AUTO_TEST_CASE(EdgeCase_ZeroBathroomsWithBothFeatures) {
    ExclusiveRoom room(1111, 500.0, 80.0, 0, true, true);

    double expected = 500.0 * 2.0 + PriceConfig::JACUZZI_FEE + PriceConfig::BUTLER_FEE;
    BOOST_REQUIRE_CLOSE(room.getActualRentPrice(), expected, 0.001);
}

BOOST_AUTO_TEST_CASE(EdgeCase_VerySmallRoomWithAllFeatures) {
    ExclusiveRoom room(1212, 350.0, 0.5, 1, true, true);

    double expected = 350.0 * 2.0 + PriceConfig::JACUZZI_FEE + PriceConfig::BUTLER_FEE;
    BOOST_REQUIRE_CLOSE(room.getActualRentPrice(), expected, 0.001);
}

BOOST_AUTO_TEST_SUITE_END()
