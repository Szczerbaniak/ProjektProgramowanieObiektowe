#include <boost/test/unit_test.hpp>
#include "model/client/ClientTypePolicy.h"

BOOST_AUTO_TEST_SUITE(ClientTypePolicySuite)

BOOST_AUTO_TEST_CASE(CalculateTypeReturnsNormal) {
    auto type1 = ClientTypePolicy::calculateType(0);
    auto type2 = ClientTypePolicy::calculateType(5);

    BOOST_REQUIRE_EQUAL(type1->getInfo(), "Normal");
    BOOST_REQUIRE_EQUAL(type2->getInfo(), "Normal");
}

BOOST_AUTO_TEST_CASE(CalculateTypeReturnsBronze) {
    auto type1 = ClientTypePolicy::calculateType(6);
    auto type2 = ClientTypePolicy::calculateType(10);

    BOOST_REQUIRE_EQUAL(type1->getInfo(), "Bronze");
    BOOST_REQUIRE_EQUAL(type2->getInfo(), "Bronze");
}

BOOST_AUTO_TEST_CASE(CalculateTypeReturnsSilver) {
    auto type1 = ClientTypePolicy::calculateType(11);
    auto type2 = ClientTypePolicy::calculateType(20);

    BOOST_REQUIRE_EQUAL(type1->getInfo(), "Silver");
    BOOST_REQUIRE_EQUAL(type2->getInfo(), "Silver");
}

BOOST_AUTO_TEST_CASE(CalculateTypeReturnsGold) {
    auto type1 = ClientTypePolicy::calculateType(21);
    auto type2 = ClientTypePolicy::calculateType(40);

    BOOST_REQUIRE_EQUAL(type1->getInfo(), "Gold");
    BOOST_REQUIRE_EQUAL(type2->getInfo(), "Gold");
}

BOOST_AUTO_TEST_CASE(CalculateTypeReturnsPlatinum) {
    auto type1 = ClientTypePolicy::calculateType(41);
    auto type2 = ClientTypePolicy::calculateType(100); // Dowolna liczba > 40

    BOOST_REQUIRE_EQUAL(type1->getInfo(), "Platinum");
    BOOST_REQUIRE_EQUAL(type2->getInfo(), "Platinum");
}

BOOST_AUTO_TEST_SUITE_END()
