#include <boost/test/unit_test.hpp>
#include "model/room/SuperiorRoom.h"
#include "model/room/PriceConfig.h"
#include "model/room/Types.h"

BOOST_AUTO_TEST_SUITE(SuperiorRoomTest)

BOOST_AUTO_TEST_CASE(ConstructorInitializesBaseValues) {
    SuperiorRoom room(201, 150.0, ViewType::street);

    BOOST_REQUIRE_EQUAL(room.getRoomNumber(), 201);
    BOOST_REQUIRE_EQUAL(room.getBasePrice(), 150.0);
}

BOOST_AUTO_TEST_CASE(GetActualRentPriceWithStreetView) {
    SuperiorRoom room(202, 100.0, ViewType::street);

    double expected = 100.0 * 1.5;
    BOOST_REQUIRE_CLOSE(room.getActualRentPrice(), expected, 0.001);
}

BOOST_AUTO_TEST_CASE(GetActualRentPriceWithGardenView) {
    SuperiorRoom room(203, 120.0, ViewType::garden);

    double expected = 120.0 * 1.5 + PriceConfig::VIEW_GARDEN_FEE;
    BOOST_REQUIRE_CLOSE(room.getActualRentPrice(), expected, 0.001);
}

BOOST_AUTO_TEST_CASE(GetActualRentPriceWithSeaView) {
    SuperiorRoom room(204, 150.0, ViewType::sea);

    double expected = 150.0 * 1.5 + PriceConfig::VIEW_SEA_FEE;
    BOOST_REQUIRE_CLOSE(room.getActualRentPrice(), expected, 0.001);
}

BOOST_AUTO_TEST_CASE(GetActualRentPriceWithMountainView) {
    SuperiorRoom room(205, 130.0, ViewType::mountain);

    double expected = 130.0 * 1.5 + PriceConfig::VIEW_MOUNTAIN_FEE;
    BOOST_REQUIRE_CLOSE(room.getActualRentPrice(), expected, 0.001);
}

BOOST_AUTO_TEST_CASE(GetActualRentPriceWithFractionalBasePrice) {
    SuperiorRoom room(206, 99.99, ViewType::sea);

    double expected = 99.99 * 1.5 + PriceConfig::VIEW_SEA_FEE;
    BOOST_REQUIRE_CLOSE(room.getActualRentPrice(), expected, 0.001);
}

BOOST_AUTO_TEST_CASE(GetInfoContainsRoomNumber) {
    SuperiorRoom room(207, 175.0, ViewType::garden);
    std::string info = room.getInfo();

    BOOST_REQUIRE(!info.empty());
    BOOST_REQUIRE_NE(info.find("207"), std::string::npos);
}

BOOST_AUTO_TEST_CASE(GetViewTypeReturnsConstructorValue) {
    SuperiorRoom roomStreet(209, 150.0, ViewType::street);
    SuperiorRoom roomSea(210, 150.0, ViewType::sea);

    BOOST_REQUIRE(roomStreet.getViewType() == ViewType::street);
    BOOST_REQUIRE(roomSea.getViewType() == ViewType::sea);
}

// Edge case tests
BOOST_AUTO_TEST_CASE(EdgeCase_VeryLargePriceWithStreetView) {
    SuperiorRoom room(301, 9999.99, ViewType::street);

    double expected = 9999.99 * 1.5;
    BOOST_REQUIRE_CLOSE(room.getActualRentPrice(), expected, 0.001);
}

BOOST_AUTO_TEST_CASE(EdgeCase_VeryLargePriceWithGardenView) {
    SuperiorRoom room(302, 10000.0, ViewType::garden);

    double expected = 10000.0 * 1.5 + PriceConfig::VIEW_GARDEN_FEE;
    BOOST_REQUIRE_CLOSE(room.getActualRentPrice(), expected, 0.001);
}

BOOST_AUTO_TEST_CASE(EdgeCase_VeryLargePriceWithSeaView) {
    SuperiorRoom room(303, 8888.88, ViewType::sea);

    double expected = 8888.88 * 1.5 + PriceConfig::VIEW_SEA_FEE;
    BOOST_REQUIRE_CLOSE(room.getActualRentPrice(), expected, 0.001);
}

BOOST_AUTO_TEST_CASE(EdgeCase_VeryLargePriceWithMountainView) {
    SuperiorRoom room(304, 7777.77, ViewType::mountain);

    double expected = 7777.77 * 1.5 + PriceConfig::VIEW_MOUNTAIN_FEE;
    BOOST_REQUIRE_CLOSE(room.getActualRentPrice(), expected, 0.001);
}

BOOST_AUTO_TEST_CASE(EdgeCase_MinimalPriceWithSeaView) {
    SuperiorRoom room(305, 0.01, ViewType::sea);

    double expected = 0.01 * 1.5 + PriceConfig::VIEW_SEA_FEE;
    BOOST_REQUIRE_CLOSE(room.getActualRentPrice(), expected, 0.001);
}

BOOST_AUTO_TEST_CASE(EdgeCase_FractionalPriceAllViewTypes) {
    SuperiorRoom room_street(306, 111.11, ViewType::street);
    SuperiorRoom room_garden(307, 222.22, ViewType::garden);
    SuperiorRoom room_sea(308, 333.33, ViewType::sea);
    SuperiorRoom room_mountain(309, 444.44, ViewType::mountain);

    BOOST_REQUIRE_CLOSE(room_street.getActualRentPrice(), 111.11 * 1.5, 0.001);
    BOOST_REQUIRE_CLOSE(room_garden.getActualRentPrice(), 222.22 * 1.5 + PriceConfig::VIEW_GARDEN_FEE, 0.001);
    BOOST_REQUIRE_CLOSE(room_sea.getActualRentPrice(), 333.33 * 1.5 + PriceConfig::VIEW_SEA_FEE, 0.001);
    BOOST_REQUIRE_CLOSE(room_mountain.getActualRentPrice(), 444.44 * 1.5 + PriceConfig::VIEW_MOUNTAIN_FEE, 0.001);
}

BOOST_AUTO_TEST_CASE(EdgeCase_InfoContainsViewType) {
    SuperiorRoom room_street(313, 150.0, ViewType::street);
    SuperiorRoom room_garden(310, 150.0, ViewType::garden);
    SuperiorRoom room_sea(311, 150.0, ViewType::sea);
    SuperiorRoom room_mountain(312, 150.0, ViewType::mountain);

    std::string info_street = room_street.getInfo();
    std::string info_garden = room_garden.getInfo();
    std::string info_sea = room_sea.getInfo();
    std::string info_mountain = room_mountain.getInfo();

    BOOST_REQUIRE_NE(info_street.find("street"), std::string::npos);
    BOOST_REQUIRE_NE(info_garden.find("garden"), std::string::npos);
    BOOST_REQUIRE_NE(info_sea.find("sea"), std::string::npos);
    BOOST_REQUIRE_NE(info_mountain.find("mountain"), std::string::npos);
}

BOOST_AUTO_TEST_SUITE_END()
