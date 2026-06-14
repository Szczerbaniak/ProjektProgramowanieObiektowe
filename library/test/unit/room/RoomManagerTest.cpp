#include <boost/test/unit_test.hpp>
#include "model/room/Room.h"
#include "model/room/RoomManager.h"
#include "model/room/RoomPredicate.h"
#include "model/core/Exceptions.h"

BOOST_AUTO_TEST_SUITE(RoomManagerTest)

BOOST_AUTO_TEST_CASE(RegisterGetUnregister) {
    RoomManager mgr;
    auto room = mgr.registerRoom(901, 120.0);

    BOOST_REQUIRE(room);
    BOOST_REQUIRE_EQUAL(room->getRoomNumber(), 901);

    auto got = mgr.getRoom(901);
    BOOST_REQUIRE(got);

    mgr.unregisterRoom(901);
    BOOST_REQUIRE_THROW(mgr.getRoom(901), ElementNotFoundException);
}

BOOST_AUTO_TEST_CASE(FindRoomsByPredicate) {
    RoomManager mgr;
    mgr.registerRoom(902, 50.0);
    mgr.registerRoom(903, 200.0);

    MaxPricePredicate pred(100.0);
    auto res = mgr.findRooms(pred);
    BOOST_REQUIRE_EQUAL(res.size(), 1);
    BOOST_REQUIRE_EQUAL(res[0]->getRoomNumber(), 902);
}

BOOST_AUTO_TEST_SUITE_END()