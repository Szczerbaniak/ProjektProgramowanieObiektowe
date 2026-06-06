#include <boost/test/unit_test.hpp>
#include "model/client/Address.h"

BOOST_AUTO_TEST_SUITE(AddressSuite)

BOOST_AUTO_TEST_CASE(ConstructorInitializationTest) {
    Address address("Łodz", "Piotrkowska", "93-212");
    BOOST_REQUIRE_EQUAL(address.getCity(), "Łodz");
    BOOST_REQUIRE_EQUAL(address.getStreet(), "Piotrkowska");
    BOOST_REQUIRE_EQUAL(address.getPostalCode(), "93-212");
}

BOOST_AUTO_TEST_SUITE_END()
