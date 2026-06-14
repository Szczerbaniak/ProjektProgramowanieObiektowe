#include <boost/test/unit_test.hpp>
#include "model/room/RoomRepository.h"
#include "model/room/StandardRoom.h"
#include "model/room/RoomPredicate.h"
#include "model/core/Exceptions.h"

BOOST_AUTO_TEST_SUITE(RoomRepositoryTest)

BOOST_AUTO_TEST_CASE(AddGetSize) {
    RoomRepository repo;
    auto r1 = std::make_shared<StandardRoom>(101, 100.0, 2);
    repo.add(r1);

    BOOST_REQUIRE_EQUAL(repo.size(), 1);
    auto got = repo.get(101);
    BOOST_REQUIRE(got);
    BOOST_REQUIRE_EQUAL(got->getRoomNumber(), 101);
}

BOOST_AUTO_TEST_CASE(PreventDuplicateAdd) {
    RoomRepository repo;
    auto r1 = std::make_shared<StandardRoom>(101, 100.0, 2);
    repo.add(r1);
    BOOST_REQUIRE_THROW(repo.add(r1), RoomAlreadyExistsException);

    BOOST_REQUIRE_EQUAL(repo.size(), 1);
}

BOOST_AUTO_TEST_CASE(RemoveRoom) {
    RoomRepository repo;
    auto r1 = std::make_shared<StandardRoom>(201, 120.0, 1);
    repo.add(r1);
    BOOST_REQUIRE_EQUAL(repo.size(), 1);

    repo.remove(*r1);
    BOOST_REQUIRE_EQUAL(repo.size(), 0);
    BOOST_REQUIRE_THROW(repo.get(201), ElementNotFoundException);
}

BOOST_AUTO_TEST_CASE(FindByMaxPrice) {
    RoomRepository repo;
    repo.add(std::make_shared<StandardRoom>(301, 50.0, 1)); // actual 60
    repo.add(std::make_shared<StandardRoom>(302, 200.0, 2)); // actual 220

    MaxPricePredicate pred(100.0);
    auto res = repo.findBy(pred);

    BOOST_REQUIRE_EQUAL(res.size(), 1);
    BOOST_REQUIRE_EQUAL(res[0]->getRoomNumber(), 301);
}

BOOST_AUTO_TEST_CASE(FindAllAndReport) {
    RoomRepository repo;
    repo.add(std::make_shared<StandardRoom>(401, 70.0, 1));
    repo.add(std::make_shared<StandardRoom>(402, 80.0, 2));

    auto all = repo.findAll();
    BOOST_REQUIRE_EQUAL(all.size(), 2);

    auto rep = repo.report();
    BOOST_REQUIRE(!rep.empty());
    BOOST_REQUIRE_NE(rep.find("401"), std::string::npos);
}

BOOST_AUTO_TEST_SUITE_END()
