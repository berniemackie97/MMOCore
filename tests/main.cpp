#include <catch2/catch_test_macros.hpp>

TEST_CASE("Placeholder test to validate Catch2 wiring", "[infrastructure]")
{
    // Expectation ensures the test target is correctly configured.
    REQUIRE(1 + 1 == 2);
}
