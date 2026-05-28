#include <boost/test/unit_test.hpp>
#include "model/client/Normal.h"
#include "model/client/Bronze.h"
#include "model/client/Silver.h"
#include "model/client/Gold.h"
#include "model/client/Platinum.h"

BOOST_AUTO_TEST_SUITE(ClientTypeSuite)

const double basePrice = 2137.0;

BOOST_AUTO_TEST_CASE(NormalClientTypeTest) {
    Normal clientType;
    BOOST_REQUIRE_EQUAL(clientType.getRequiredRentCount(), 0);
    BOOST_REQUIRE_EQUAL(clientType.getInfo(), "Normal");
    BOOST_REQUIRE_CLOSE(clientType.applyDiscountPrice(basePrice), basePrice * 1.00, 0.001);
}

BOOST_AUTO_TEST_CASE(BronzeClientTypeTest) {
    Bronze clientType;
    BOOST_REQUIRE_EQUAL(clientType.getRequiredRentCount(), 6);
    BOOST_REQUIRE_EQUAL(clientType.getInfo(), "Bronze");
    BOOST_REQUIRE_CLOSE(clientType.applyDiscountPrice(basePrice), basePrice * 0.95, 0.001);
}

BOOST_AUTO_TEST_CASE(SilverClientTypeTest) {
    Silver clientType;
    BOOST_REQUIRE_EQUAL(clientType.getRequiredRentCount(), 11);
    BOOST_REQUIRE_EQUAL(clientType.getInfo(), "Silver");
    BOOST_REQUIRE_CLOSE(clientType.applyDiscountPrice(basePrice), basePrice * 0.90, 0.001);
}

BOOST_AUTO_TEST_CASE(GoldClientTypeTest) {
    Gold clientType;
    BOOST_REQUIRE_EQUAL(clientType.getRequiredRentCount(), 21);
    BOOST_REQUIRE_EQUAL(clientType.getInfo(), "Gold");
    BOOST_REQUIRE_CLOSE(clientType.applyDiscountPrice(basePrice), basePrice * 0.85, 0.001);
}

BOOST_AUTO_TEST_CASE(PlatinumClientTypeTest) {
    Platinum clientType;
    BOOST_REQUIRE_EQUAL(clientType.getRequiredRentCount(), 41);
    BOOST_REQUIRE_EQUAL(clientType.getInfo(), "Platinum");
    BOOST_REQUIRE_CLOSE(clientType.applyDiscountPrice(basePrice), basePrice * 0.80, 0.001);
}

BOOST_AUTO_TEST_SUITE_END()
