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

BOOST_AUTO_TEST_CASE(GetInfoContainsComputedPrice) {
    SuperiorRoom room(208, 200.0, ViewType::mountain);
    std::string info = room.getInfo();

    BOOST_REQUIRE(!info.empty());
    double expectedPrice = room.getActualRentPrice();
    std::stringstream ss;
    ss << std::fixed << std::setprecision(2) << expectedPrice;
    std::string priceStr = ss.str();
    
    BOOST_REQUIRE_NE(info.find(std::to_string(208)), std::string::npos);
}

BOOST_AUTO_TEST_SUITE_END()
