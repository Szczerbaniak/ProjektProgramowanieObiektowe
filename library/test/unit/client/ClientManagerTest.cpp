#include <boost/test/unit_test.hpp>
#include "model/client/ClientManager.h"
#include "model/client/Normal.h"
#include "model/client/Bronze.h"

struct TestClientManager {
    ClientManager manager;
    Address address{"Piotrkow", "Slowackiego", "97-300"};
    std::shared_ptr<ClientType> defaultType = std::make_shared<Normal>();
};

BOOST_FIXTURE_TEST_SUITE(ClientManagerSuite, TestClientManager)

BOOST_AUTO_TEST_CASE(RegisterAndGetClient) {
    ClientPtr client = manager.registerClient("123", "Jan", "Kowalski", address, defaultType);

    BOOST_REQUIRE(client != nullptr);
    BOOST_REQUIRE_EQUAL(client->getPersonalId(), "123");

    ClientPtr found = manager.getClient("123");
    BOOST_REQUIRE_EQUAL(found, client);
}

BOOST_AUTO_TEST_CASE(RegisterDuplicateClientFails) {
    manager.registerClient("123", "Jan", "Kowalski", address, defaultType);
    ClientPtr duplicate = manager.registerClient("123", "Anna", "Nowak", address, defaultType);

    BOOST_REQUIRE(duplicate == nullptr);
    BOOST_REQUIRE_EQUAL(manager.findAllClients().size(), 1);
}

BOOST_AUTO_TEST_CASE(UnregisterClient) {
    manager.registerClient("123", "Jan", "Kowalski", address, defaultType);
    manager.unregisterClient("123");

    BOOST_REQUIRE(manager.getClient("123") == nullptr);
    BOOST_REQUIRE_EQUAL(manager.findAllClients().size(), 0);
}

BOOST_AUTO_TEST_CASE(FindClientsWithPredicate) {
    manager.registerClient("123", "Jan", "Kowalski", address, defaultType);
    manager.registerClient("456", "Anna", "Kowalski", address, defaultType);

    auto predicate = [](ClientPtr c) { return c->getLastName() == "Kowalski"; };
    std::vector<ClientPtr> found = manager.findClients(predicate);

    BOOST_REQUIRE_EQUAL(found.size(), 2);
}

BOOST_AUTO_TEST_CASE(ChangeClientTypeBasedOnRentCount) {

    ClientPtr client = manager.registerClient("123", "Jan", "Kowalski", address, defaultType);
    BOOST_REQUIRE_EQUAL(client->getInfo().find("Normal"), std::string::npos);


    manager.unregisterClient("123");
    ClientPtr experiencedClient = std::make_shared<Client>("123", "Jan", "Kowalski", address, 6, defaultType);


    manager.changeClientType(experiencedClient);

    BOOST_REQUIRE_CLOSE(experiencedClient->applyDiscountPrice(100.0), 95.0, 0.001);
}

BOOST_AUTO_TEST_SUITE_END()
