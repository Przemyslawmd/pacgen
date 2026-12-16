
include(FetchContent)
FetchContent_Declare(
    googletest
    GIT_REPOSITORY https://github.com/google/googletest.git
    GIT_TAG v1.18.0
)
set(INSTALL_GTEST OFF CACHE BOOL "" FORCE)
set(BUILD_GMOCK OFF CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

include(GoogleTest)

add_executable(
    pacgenTests
    main.cpp
    creatorTest.cpp
    tabs/tabLinkTest.cpp
    tabs/tabInternetTest.cpp
)

target_include_directories(pacgenTests PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}")
target_link_libraries(pacgenTests PRIVATE pacgen_core GTest::gtest)


gtest_discover_tests(
    pacgenTests
    DISCOVERY_MODE PRE_TEST
    PROPERTIES ENVIRONMENT "QT_QPA_PLATFORM=offscreen"
)
