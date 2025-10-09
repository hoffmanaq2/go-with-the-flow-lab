#include <catch2/catch_test_macros.hpp>
#include <catch2/benchmark/catch_benchmark.hpp>
#include <catch2/benchmark/catch_constructor.hpp>
#include <catch2/generators/catch_generators_range.hpp>

#include "../src/heat_flow_printer.hpp"
#include "../src/heat_flow.hpp"
#include <map>
//I AM NOT SURE ABOUT THIS TESTING
//This required a lot of looking up ways to test something like a "print" function
//This does not make sense to me at all :(

// Z - ZERO
TEST_CASE("Printer works with zero sections")
{
    std::map<int, float> sources;
    HeatFlow flow(0, 0, 0.1, sources);
    HeatFlowPrinter printer(flow);

    std::ostringstream output;
    std::streambuf* old_buf = std::cout.rdbuf(output.rdbuf()); // redirect cout
    printer.pretty_print();
    std::cout.rdbuf(old_buf); // restore

    REQUIRE(output.str().size() > 0); // printed something
}

// O - ONE
TEST_CASE("Printer works with one section")
{
    std::map<int, float> sources;
    HeatFlow flow(25, 1, 0.1, sources);
    HeatFlowPrinter printer(flow);

    std::ostringstream output;
    std::streambuf* old_buf = std::cout.rdbuf(output.rdbuf());
    printer.pretty_print();
    std::cout.rdbuf(old_buf);

    REQUIRE(output.str().find("25.0") != std::string::npos);
}

// M - MANY
TEST_CASE("Printer prints multiple sections")
{
    std::map<int, float> sources;
    sources[0] = 100;
    HeatFlow flow(10, 5, 0.1, sources);
    HeatFlowPrinter printer(flow);

    std::ostringstream output;
    std::streambuf* old_buf = std::cout.rdbuf(output.rdbuf());
    printer.pretty_print();
    std::cout.rdbuf(old_buf);

    REQUIRE(output.str().find("100.0") != std::string::npos);
}

// B - BOUNDARIES
TEST_CASE("Printer handles boundary sources correctly")
{
    std::map<int, float> sources;
    sources[4] = 50;
    HeatFlow flow(20, 5, 0.1, sources);
    HeatFlowPrinter printer(flow);

    std::ostringstream output;
    std::streambuf* old_buf = std::cout.rdbuf(output.rdbuf());
    printer.pretty_print();
    std::cout.rdbuf(old_buf);

    REQUIRE(output.str().find("50.0") != std::string::npos);
}

// I - INTERFACES
TEST_CASE("Printer can connect to HeatFlow correctly")
{
    std::map<int, float> sources;
    HeatFlow flow(15, 3, 0.1, sources);
    HeatFlowPrinter printer(flow);

    std::ostringstream output;
    std::streambuf* old_buf = std::cout.rdbuf(output.rdbuf());
    printer.pretty_print();
    std::cout.rdbuf(old_buf);

    REQUIRE(output.str().find("15.0") != std::string::npos);
}

// E - EXCEPTIONS
TEST_CASE("Printer handles negative temperatures")
{
    std::map<int, float> sources;
    sources[1] = -50;
    HeatFlow flow(10, 3, 0.1, sources);
    HeatFlowPrinter printer(flow);

    std::ostringstream output;
    std::streambuf* old_buf = std::cout.rdbuf(output.rdbuf());
    printer.pretty_print();
    std::cout.rdbuf(old_buf);

    REQUIRE(output.str().find("-50.0") != std::string::npos);
}

// S - SAMPLE
TEST_CASE("Printer shows realistic output after a tick")
{
    std::map<int, float> sources;
    sources[0] = 100;

    HeatFlow flow(10, 5, 0.1, sources);
    HeatFlowPrinter printer(flow);
    flow.tick();

    std::ostringstream output;
    std::streambuf* old_buf = std::cout.rdbuf(output.rdbuf());
    printer.pretty_print();
    std::cout.rdbuf(old_buf);

    REQUIRE(output.str().find("100.0") != std::string::npos);
}