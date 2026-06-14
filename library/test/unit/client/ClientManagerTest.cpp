#include <boost/test/unit_test.hpp>
#include "model/client/ClientManager.h"
#include "model/client/Normal.h"
#include "model/client/Bronze.h"
#include "model/core/Exceptions.h"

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
    BOOST_REQUIRE_THROW(manager.registerClient("123", "Anna", "Nowak", address, defaultType), ClientAlreadyExistsException);

    BOOST_REQUIRE_EQUAL(manager.findAllClients().size(), 1);
}

BOOST_AUTO_TEST_CASE(UnregisterClient) {
    manager.registerClient("123", "Jan", "Kowalski", address, defaultType);
    manager.unregisterClient("123");

    BOOST_REQUIRE_THROW(manager.getClient("123"), ElementNotFoundException);
    BOOST_REQUIRE_EQUAL(manager.findAllClients().size(), 0);
}

BOOST_AUTO_TEST_CASE(FindClientsWithPredicate) {
    manager.registerClient("123", "Jan", "Kowalski", address, defaultType);
    manager.registerClient("456", "Anna", "Kowalski", address, defaultType);

    auto predicate = [](const ClientPtr& c) { return c->getLastName() == "Kowalski"; };
    std::vector<ClientPtr> found = manager.findClients(predicate);

    BOOST_REQUIRE_EQUAL(found.size(), 2);
}

BOOST_AUTO_TEST_CASE(ChangeClientTypeBasedOnRentCount) {
    ClientPtr experiencedClient = std::make_shared<Client>("123", "Jan", "Kowalski", address, 6, std::make_shared<Normal>());

    BOOST_REQUIRE(experiencedClient->getFullInfo().find("Normal") != std::string::npos);

    manager.changeClientType(experiencedClient);

    BOOST_REQUIRE(experiencedClient->getFullInfo().find("Bronze") != std::string::npos);
    BOOST_REQUIRE_CLOSE(experiencedClient->applyDiscountPrice(100.0), 95.0, 0.001);
}

BOOST_AUTO_TEST_SUITE_END()