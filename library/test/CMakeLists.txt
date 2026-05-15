# Test configuration for Library
enable_testing()

# Find GTest
find_package(GTest REQUIRED)

# Test sources
set(ROOM_TEST_SOURCES
    unit/room/StandardRoomTest.cpp
    unit/room/DeluxeRoomTest.cpp
    unit/room/ExclusiveRoomTest.cpp
    unit/room/SuperiorRoomTest.cpp
)

# Create test executable
add_executable(RoomTests ${ROOM_TEST_SOURCES})

# Link test executable with Library and GTest
target_link_libraries(RoomTests
    PRIVATE Library
    PRIVATE GTest::gtest
    PRIVATE GTest::gtest_main
)

# Include directories for tests
target_include_directories(RoomTests PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/../include
)

# Add tests to CTest
add_test(NAME RoomTests COMMAND RoomTests)
add_dependencies(check LibraryTester)
