file(GLOB_RECURSE SRC_FILES CONFIGURE_DEPENDS "src/*.cpp")

add_executable(PokerGameStaticLibTests ${SRC_FILES})

include(GoogleTest)
gtest_discover_tests(PokerGameStaticLibTests)

target_link_libraries(PokerGameStaticLibTests PRIVATE PokerGameStaticLib)
target_link_libraries(PokerGameStaticLibTests PRIVATE GTest::gtest_main)