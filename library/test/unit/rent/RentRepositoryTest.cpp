#include <boost/test/unit_test.hpp>
#include "model/rent/RentRepository.h"
#include "model/client/Client.h"
#include "model/room/StandardRoom.h"
#include "model/client/Normal.h"
#include "model/rent/typedefs.h"
#include "model/core/Exceptions.h"

struct TestRentRepository {
    RentRepository repo;
    RentPtr rent1;
    RentPtr rent2;

    TestRentRepository() {
        auto address = std::make_shared<Address>("Test", "Test", "12-345");
        auto client = std::make_shared<Client>("123", "Test", "Client", *address, 0, std::make_shared<Normal>());
        auto room = std::make_shared<StandardRoom>(101, 100.0, 2);

        rent1 = std::make_shared<Rent>(1, client, room, boost::posix_time::second_clock::local_time());
        rent2 = std::make_shared<Rent>(2, client, room, boost::posix_time::second_clock::local_time());
    }
};

BOOST_FIXTURE_TEST_SUITE(RentRepositorySuite, TestRentRepository)

BOOST_AUTO_TEST_CASE(AddAndGetRent) {
    repo.add(rent1);
    BOOST_REQUIRE_EQUAL(repo.size(), 1);

    RentPtr found = repo.get(1);
    BOOST_REQUIRE(found != nullptr);
    BOOST_REQUIRE_EQUAL(found->getId(), 1);
}

BOOST_AUTO_TEST_CASE(AddNullRentThrows) {
    BOOST_REQUIRE_THROW(repo.add(nullptr), std::invalid_argument);
    BOOST_REQUIRE_EQUAL(repo.size(), 0);
}

BOOST_AUTO_TEST_CASE(AddExistingRentThrows) {
    repo.add(rent1);
    BOOST_REQUIRE_THROW(repo.add(rent1), HotelException);
    BOOST_REQUIRE_EQUAL(repo.size(), 1);
}

BOOST_AUTO_TEST_CASE(RemoveRent) {
    repo.add(rent1);
    repo.add(rent2);
    BOOST_REQUIRE_EQUAL(repo.size(), 2);

    repo.remove(rent1);
    BOOST_REQUIRE_EQUAL(repo.size(), 1);
    BOOST_REQUIRE_THROW(repo.get(1), ElementNotFoundException);
    BOOST_REQUIRE(repo.get(2) != nullptr);
}

BOOST_AUTO_TEST_CASE(FindByPredicate) {
    repo.add(rent1);
    repo.add(rent2);

    auto predicate = [](const RentPtr& r) { return r->getId() == 2; };
    std::vector<RentPtr> found = repo.findBy(predicate);

    BOOST_REQUIRE_EQUAL(found.size(), 1);
    BOOST_REQUIRE_EQUAL(found[0]->getId(), 2);
}

BOOST_AUTO_TEST_SUITE_END()