#include "../src/heat_flow_printer.hpp"

#include <iostream>
#include <iomanip> // for setw and setprecision (to control number formatting)

// Constructor: links printer to the heat flow simulation
HeatFlowPrinter::HeatFlowPrinter(HeatFlow &heat_flow) : flow(heat_flow) {}

// pretty_print(): prints a simple box-style temperature table
void HeatFlowPrinter::pretty_print()
{
    std::vector<float> temps = flow.get_temperatures();
    int n = (int)temps.size();

    // Top border
    std::cout << "+";
    for (int i = 0; i < n; i++)
    {
        std::cout << "------+";
    }
    std::cout << std::endl;

    // Temperatures row
    std::cout << "|";
    for (int i = 0; i < n; i++)
    {
        std::cout << " " << std::setw(5) << std::fixed << std::setprecision(1) << temps[i] << " |";
    }
    std::cout << std::endl;

    // Bottom border
    std::cout << "+";
    for (int i = 0; i < n; i++)
    {
        std::cout << "------+";
    }
    std::cout << std::endl;
}