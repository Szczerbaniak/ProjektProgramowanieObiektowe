#include <boost/test/unit_test.hpp>
#include "model/client/Client.h"
#include "model/client/Address.h"
#include "model/client/Normal.h"
#include <memory>

BOOST_AUTO_TEST_SUITE(ClientSuite)

struct TestClient {
    std::shared_ptr<Address> address;
    std::shared_ptr<ClientType> clientType;
    std::shared_ptr<Client> client;

    TestClient() {
        address = std::make_shared<Address>("Piotrkow", "Slowackiego", "97-300");
        clientType = std::make_shared<Normal>();
    }
};

BOOST_FIXTURE_TEST_SUITE(ClientTests, TestClient)


BOOST_AUTO_TEST_CASE(ConstructorWithVariablesTest) {

    Client client("123456789", "Jan", "Kowalski", *address, 0, clientType);


    BOOST_REQUIRE_EQUAL(client.getPersonalId(), "123456789");
    BOOST_REQUIRE_EQUAL(client.getFirstName(), "Jan");
    BOOST_REQUIRE_EQUAL(client.getLastName(), "Kowalski");
    BOOST_REQUIRE_EQUAL(client.getNumberOfRentTimes(), 0);


    BOOST_REQUIRE_CLOSE(client.applyDiscountPrice(100.0), 100.0, 0.001);
}

BOOST_AUTO_TEST_CASE(IncrementRentCountTest) {
    Client client("123456789", "Jan", "Kowalski", *address, 5, clientType);

    BOOST_REQUIRE_EQUAL(client.getNumberOfRentTimes(), 5);

    client.incrementRentCount();
    BOOST_REQUIRE_EQUAL(client.getNumberOfRentTimes(), 6);

    client.incrementRentCount();
    BOOST_REQUIRE_EQUAL(client.getNumberOfRentTimes(), 7);
}

BOOST_AUTO_TEST_CASE(ConstructorWithInlineCreationTest) {

    Client client("987654321", "Anna", "Nowak",

    Address("Warszawa", "Marszalkowska", "00-001"),

    5,

    std::make_shared<Normal>()

    );

    BOOST_REQUIRE_EQUAL(client.getPersonalId(), "987654321");
    BOOST_REQUIRE_EQUAL(client.getFirstName(), "Anna");
    BOOST_REQUIRE_EQUAL(client.getLastName(), "Nowak");
    BOOST_REQUIRE_EQUAL(client.getNumberOfRentTimes(), 5);
}

BOOST_AUTO_TEST_SUITE_END()

BOOST_AUTO_TEST_SUITE_END()