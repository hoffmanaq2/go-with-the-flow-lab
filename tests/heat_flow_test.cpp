#include <catch2/catch_test_macros.hpp>
#include <catch2/benchmark/catch_benchmark.hpp>
#include <catch2/benchmark/catch_constructor.hpp>
#include <catch2/generators/catch_generators_range.hpp>

#include "../src/heat_flow.hpp"

// Z - ZERO: test with no sections
TEST_CASE("Zero sections should produce empty temperature list")
{
    std::map<int, float> sources;
    HeatFlow flow(10, 0, 0.1, sources);
    std::vector<float> temps = flow.get_temperatures();

    REQUIRE(temps.size() == 0);
}

// O - ONE: test with one section
TEST_CASE("One section should not change after tick")
{
    std::map<int, float> sources;
    HeatFlow flow(25, 1, 0.1, sources);
    std::vector<float> before = flow.get_temperatures();
    flow.tick();
    std::vector<float> after = flow.get_temperatures();

    REQUIRE(before.size() == 1);
    REQUIRE(after[0] == before[0]);
}

// M - MANY: test with multiple sections
TEST_CASE("Many sections should update correctly")
{
    std::map<int, float> sources;
    sources[0] = 100; // heat source at left end

    HeatFlow flow(10, 5, 0.1, sources);
    std::vector<float> before = flow.get_temperatures();

    flow.tick();
    std::vector<float> after = flow.get_temperatures();

    REQUIRE(after[0] == 100);
    REQUIRE(after[1] > before[1]); // heat should spread right
}

// B - BOUNDARIES: check edges stay correct
TEST_CASE("Boundary positions should stay consistent")
{
    std::map<int, float> sources;
    sources[4] = 50; // sink at right end

    HeatFlow flow(20, 5, 0.1, sources);
    std::vector<float> before = flow.get_temperatures();

    flow.tick();
    std::vector<float> after = flow.get_temperatures();

    REQUIRE(after[4] == 50);
    REQUIRE(after[0] == before[0]);
}

// I - INTERFACES: check basic data access
TEST_CASE("Interface get_temperatures works")
{
    std::map<int, float> sources;
    HeatFlow flow(15, 3, 0.1, sources);

    std::vector<float> temps = flow.get_temperatures();

    REQUIRE(temps.size() == 3);
    REQUIRE(temps[0] == 15);
}

// E - EXCEPTIONS: K = 0 means no heat flow
TEST_CASE("K = 0 means temperatures stay same")
{
    std::map<int, float> sources;
    HeatFlow flow(30, 4, 0.0, sources);

    std::vector<float> before = flow.get_temperatures();
    flow.tick();
    std::vector<float> after = flow.get_temperatures();

    REQUIRE(before == after);
}

// S - SAMPLE: realistic example
TEST_CASE("Sample heat flow behaves as expected")
{
    std::map<int, float> sources;
    sources[0] = 100;

    HeatFlow flow(10, 5, 0.1, sources);
    flow.tick();
    std::vector<float> temps = flow.get_temperatures();

    REQUIRE(temps[0] == 100);
    REQUIRE(temps[1] > 10);
    REQUIRE(temps[4] == 10);
}