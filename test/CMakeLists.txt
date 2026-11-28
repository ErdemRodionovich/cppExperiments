enable_testing()

find_package(GTest REQUIRED)

add_executable(test_hello test.cpp)
target_link_libraries(test_hello GTest::gtest GTest::gtest_main compiler_flags)

add_executable(test_DependencyCheckWithCreators test_DependencyCheckWithCreators.cpp)
target_link_libraries(test_DependencyCheckWithCreators GTest::gtest GTest::gmock GTest::gmock_main compiler_flags)
target_include_directories(test_DependencyCheckWithCreators 
    PRIVATE 
        ${CMAKE_CURRENT_SOURCE_DIR}/../include
        ${CMAKE_CURRENT_SOURCE_DIR}/../src
        ${CMAKE_CURRENT_SOURCE_DIR}/Mocks
        ${CMAKE_CURRENT_SOURCE_DIR}/MocksWithCreator
)

add_executable(test_DependencyCheckWithSetups test_DependencyCheckWithSetups.cpp)
target_link_libraries(test_DependencyCheckWithSetups GTest::gtest GTest::gmock GTest::gmock_main compiler_flags)
target_include_directories(test_DependencyCheckWithSetups
    PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/../include
        ${CMAKE_CURRENT_SOURCE_DIR}/../src
        ${CMAKE_CURRENT_SOURCE_DIR}/Mocks
        ${CMAKE_CURRENT_SOURCE_DIR}/MocksWithSetup
)

include(GoogleTest)
gtest_discover_tests(test_hello)