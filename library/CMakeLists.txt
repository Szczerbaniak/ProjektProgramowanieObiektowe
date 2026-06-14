cmake_minimum_required(VERSION 3.5)
project(Library)

set(SOURCE_FILES
        # Room module
        src/model/room/Room.cpp
        src/model/room/StandardRoom.cpp
        src/model/room/PremiumRoom.cpp
        src/model/room/DeluxeRoom.cpp
        src/model/room/ExclusiveRoom.cpp
        src/model/room/SuperiorRoom.cpp
        src/model/room/RoomRepository.cpp
        src/model/room/RoomManager.cpp

        # Client module
        src/model/client/Address.cpp
        src/model/client/Client.cpp
        src/model/client/ClientType.cpp
        src/model/client/Normal.cpp
        src/model/client/Bronze.cpp
        src/model/client/Silver.cpp
        src/model/client/Gold.cpp
        src/model/client/Platinum.cpp
        src/model/client/ClientTypePolicy.cpp
        src/model/client/ClientRepository.cpp
        src/model/client/ClientManager.cpp

        # Rent module
        src/model/rent/Rent.cpp
        src/model/rent/RentRepository.cpp
        src/model/rent/RentManager.cpp

        # Exceptions
        include/model/core/LogicContainer.h
)

add_library(Library ${SOURCE_FILES})

target_include_directories(Library PUBLIC include)

enable_testing()
find_package (Boost 1.80.0 COMPONENTS "unit_test_framework" "date_time" REQUIRED)

include_directories(
        ${CMAKE_CURRENT_SOURCE_DIR}/include
        ${Boost_INCLUDE_DIRS}
)

set(SOURCE_TEST_FILES
        # Room tests
        test/unit/room/StandardRoomTest.cpp
        test/unit/room/DeluxeRoomTest.cpp
        test/unit/room/ExclusiveRoomTest.cpp
        test/unit/room/SuperiorRoomTest.cpp
        test/unit/room/RoomRepositoryTest.cpp
        test/unit/room/RoomManagerTest.cpp

        # Client tests
        test/unit/client/ClientTypeTest.cpp
        test/unit/client/AddressTest.cpp
        test/unit/client/ClientTest.cpp
        test/unit/client/ClientTypePolicyTest.cpp
        test/unit/client/ClientRepositoryTest.cpp
        test/unit/client/ClientManagerTest.cpp

        # Rent tests
        test/unit/rent/RentTest.cpp
        test/unit/rent/RentRepositoryTest.cpp
        test/unit/rent/RentManagerTest.cpp
        test/integration/LogicContainerIntegrationTest.cpp
)

add_executable (LibraryTester ${SOURCE_TEST_FILES})

target_compile_definitions(LibraryTester PRIVATE BOOST_TEST_DYN_LINK)

target_link_libraries (LibraryTester
        Library
        ${Boost_UNIT_TEST_FRAMEWORK_LIBRARY}
        ${Boost_DATE_TIME_LIBRARY}
)

add_test(NAME LibraryTest COMMAND $<TARGET_FILE:LibraryTester>
        --report_level=detailed
        --log_level=all
        --color_output=yes
)

add_custom_target(check ${CMAKE_COMMAND} -E env CTEST_OUTPUT_ON_FAILURE=1 BOOST_TEST_LOG_LEVEL=all
${CMAKE_CTEST_COMMAND} --verbose --output-on-failure
WORKING_DIRECTORY ${CMAKE_BINARY_DIR})

add_dependencies(check LibraryTester)
