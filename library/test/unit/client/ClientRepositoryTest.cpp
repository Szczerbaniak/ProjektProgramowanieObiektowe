#include <boost/test/unit_test.hpp>
#include "model/client/ClientRepository.h"
#include "model/client/Client.h"
#include "model/client/Address.h"
#include "model/client/Normal.h"

struct TestClientRepository {
    ClientRepository repo;
    ClientPtr client1;
    ClientPtr client2;

    TestClientRepository() {
        auto address1 = std::make_shared<Address>("Piotrkow", "Slowackiego", "97-300");
        auto address2 = std::make_shared<Address>("Warszawa", "Marszalkowska", "00-001");
        client1 = std::make_shared<Client>("12345", "Jan", "Kowalski", *address1, 0, std::make_shared<Normal>());
        client2 = std::make_shared<Client>("67890", "Anna", "Nowak", *address2, 5, std::make_shared<Normal>());
    }
};

BOOST_FIXTURE_TEST_SUITE(ClientRepositorySuite, TestClientRepository)

BOOST_AUTO_TEST_CASE(AddAndGetClient) {
    repo.add(client1);
    BOOST_REQUIRE_EQUAL(repo.size(), 1);

    ClientPtr found = repo.get("12345");
    BOOST_REQUIRE(found != nullptr);
    BOOST_REQUIRE_EQUAL(found->getFirstName(), "Jan");
}

BOOST_AUTO_TEST_CASE(AddNullClientDoesNotIncreaseSize) {
    repo.add(nullptr);
    BOOST_REQUIRE_EQUAL(repo.size(), 0);
}

BOOST_AUTO_TEST_CASE(AddExistingClientDoesNotDuplicate) {
    repo.add(client1);
    repo.add(client1);
    BOOST_REQUIRE_EQUAL(repo.size(), 1);
}

BOOST_AUTO_TEST_CASE(RemoveClient) {
    repo.add(client1);
    repo.add(client2);
    BOOST_REQUIRE_EQUAL(repo.size(), 2);

    repo.remove(client1);
    BOOST_REQUIRE_EQUAL(repo.size(), 1);
    BOOST_REQUIRE(repo.get("12345") == nullptr);
    BOOST_REQUIRE(repo.get("67890") != nullptr);
}

BOOST_AUTO_TEST_CASE(FindAllClients) {
    repo.add(client1);
    repo.add(client2);

    std::vector<ClientPtr> all = repo.findAll();
    BOOST_REQUIRE_EQUAL(all.size(), 2);
}

BOOST_AUTO_TEST_CASE(FindByPredicate) {
    repo.add(client1);
    repo.add(client2);


    auto predicate = [](ClientPtr c) {
        return c->getFullInfo().find("Piotrkow") != std::string::npos;
    };

    std::vector<ClientPtr> found = repo.findBy(predicate);
    BOOST_REQUIRE_EQUAL(found.size(), 1);
    BOOST_REQUIRE_EQUAL(found[0]->getPersonalId(), "12345");
}

BOOST_AUTO_TEST_CASE(ReportIsNotEmpty) {
    repo.add(client1);
    std::string report = repo.report();
    BOOST_REQUIRE(!report.empty());
    BOOST_REQUIRE_NE(report.find("Jan Kowalski"), std::string::npos);
}

BOOST_AUTO_TEST_SUITE_END()
