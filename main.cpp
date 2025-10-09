#include "src/heat_flow.hpp"
#include "src/heat_flow_printer.hpp"

#include <iostream>
#include <map>

int main()
{
    float initial_temperature;
    int number_of_sections;
    float K;
    int num_sources;

    // 1️. Ask user for the basic simulation info
    std::cout << "Enter the initial temperature of the rod:\n";
    std::cin >> initial_temperature;

    std::cout << "Enter the number of sections in the rod:\n";
    std::cin >> number_of_sections;

    std::cout << "Enter the constant K:\n";
    std::cin >> K;

    // 2️. Ask for sources/sinks
    std::cout << "How many sources or sinks do you want to add?\n";
    std::cin >> num_sources;

    std::map<int, float> sources_and_sinks;

    for (int i = 0; i < num_sources; i++)
    {
        int position;
        float temperature;

        std::cout << "Source/Sink #" << (i + 1) << ":\n";
        std::cout << "Enter the position (0 to " << number_of_sections - 1 << "):\n";
        std::cin >> position;

        std::cout << "Enter the fixed temperature at that position:\n";
        std::cin >> temperature;

        sources_and_sinks[position] = temperature;
    }

    // 3. Create the simulation
    HeatFlow flow(initial_temperature, number_of_sections, K, sources_and_sinks);
    HeatFlowPrinter printer(flow);

    // 4️. Print the starting rod (before any changes)
    std::cout << "\nStarting temperatures:\n";
    printer.pretty_print();
    std::cout << std::endl;

    // 5. Ask how many time steps to simulate
    int steps;
    std::cout << "How many time steps would you like to simulate?\n";
    std::cin >> steps;

    // 6️. Run simulation and print after each step
    for (int step = 0; step < steps; step++)
    {
        flow.tick();
        std::cout << "After step " << (step + 1) << ":\n";
        printer.pretty_print();
        std::cout << std::endl;
    }

    std::cout << "Simulation complete!" << std::endl;

    return 0;
}
