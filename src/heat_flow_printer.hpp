#include "../src/heat_flow.hpp"
#pragma once
#include <iostream>
#include <iomanip>

// This class prints the temperatures of the rod neatly
class HeatFlowPrinter
{
private:
    HeatFlow &flow; // reference to the HeatFlow object

public:
    HeatFlowPrinter(HeatFlow &heat_flow);
    void pretty_print();
};