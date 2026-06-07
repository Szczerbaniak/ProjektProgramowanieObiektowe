cmake_minimum_required(VERSION 3.5)
project(Library)

set(SOURCE_FILES
        src/model/room/Room.cpp
        src/model/room/StandardRoom.cpp
        src/model/room/PremiumRoom.cpp
        src/model/room/DeluxeRoom.cpp
        src/model/room/ExclusiveRoom.cpp
        src/model/room/SuperiorRoom.cpp
        src/model/room/RoomRepository.cpp
        src/model/room/RoomManager.cpp
        src/model/client/Address.cpp
        src/model/client/Client.cpp
        include/model/client/Client.h
        src/model/client/ClientType.cpp
        include/model/client/ClientType.h
        src/model/client/Normal.cpp
        include/model/client/Normal.h
        src/model/client/Bronze.cpp
        include/model/client/Bronze.h
        src/model/client/Silver.cpp
        include/model/client/Silver.h
        src/model/client/Gold.cpp
        include/model/client/Gold.h
        src/model/client/Platinum.cpp
        include/model/client/Platinum.h
        src/model/client/ClientTypePolicy.cpp
        include/model/client/ClientTypePolicy.h
        src/model/client/ClientRepository.cpp
        include/model/client/ClientRepository.h
        src/model/client/ClientManager.cpp
        include/model/client/ClientManager.h
        include/model/client/typedefs.h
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
        test/unit/room/StandardRoomTest.cpp
        test/unit/room/DeluxeRoomTest.cpp
        test/unit/room/ExclusiveRoomTest.cpp
        test/unit/room/SuperiorRoomTest.cpp
<<<<<<< HEAD
        test/unit/room/RoomRepositoryTest.cpp
        test/unit/room/RoomManagerTest.cpp

=======
        test/unit/client/ClientTypeTest.cpp
        test/unit/client/AddressTest.cpp
        test/unit/client/ClientTest.cpp
        test/unit/client/ClientTypePolicyTest.cpp
        test/unit/client/ClientRepositoryTest.cpp
        test/unit/client/ClientManagerTest.cpp
        src/model/client/Address.cpp
        src/model/client/Client.cpp
        include/model/client/Client.h
        src/model/client/ClientType.cpp
        include/model/client/ClientType.h
        src/model/client/Normal.cpp
        include/model/client/Normal.h
        src/model/client/Bronze.cpp
        include/model/client/Bronze.h
        src/model/client/Silver.cpp
        include/model/client/Silver.h
        src/model/client/Gold.cpp
        include/model/client/Gold.h
        src/model/client/Platinum.cpp
        include/model/client/Platinum.h
        src/model/client/ClientTypePolicy.cpp
        include/model/client/ClientTypePolicy.h
        src/model/client/ClientRepository.cpp
        include/model/client/ClientRepository.h
        src/model/client/ClientManager.cpp
        include/model/client/ClientManager.h
        include/model/client/typedefs.h
>>>>>>> main
) # tu w przyszłości będą dodawane pliki źródłowe testów

add_executable (LibraryTester ${SOURCE_TEST_FILES})

# Boost Unit Test Framework setup
target_compile_definitions(LibraryTester PRIVATE BOOST_TEST_DYN_LINK)

#dołącz bibliotekę z testowanymi klasami oraz bibliotekę boost.test do programu testów
target_link_libraries (LibraryTester
        Library
        ${Boost_UNIT_TEST_FRAMEWORK_LIBRARY}
        ${Boost_DATE_TIME_LIBRARY}
        )
        

#dodaj test LibraryTest. Instrukcji cmake add_test może być wiele.
#Dodatkowe parametry wpływają na szczegółowość generowanego raportu. Standardowo znajduje się on w Testing/Temporary.
add_test(NAME LibraryTest COMMAND $<TARGET_FILE:LibraryTester>
        --report_level=detailed
        --log_level=all
        --color_output=yes
        )

add_custom_target(check ${CMAKE_COMMAND} -E env CTEST_OUTPUT_ON_FAILURE=1 BOOST_TEST_LOG_LEVEL=all
${CMAKE_CTEST_COMMAND} --verbose --output-on-failure
WORKING_DIRECTORY ${CMAKE_BINARY_DIR})


add_dependencies(check LibraryTester)