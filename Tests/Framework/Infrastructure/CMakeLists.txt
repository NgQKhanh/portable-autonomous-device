
add_executable(infrastructure_test
   # Utilities
   Utilities/Test_StaticList.cpp
)

# Link with Google Test
target_link_libraries(infrastructure_test
   PRIVATE
      infrastructure
      GTest::gtest_main
)

# Inform CTest to scan test cases
include(GoogleTest)
gtest_discover_tests(infrastructure_test)