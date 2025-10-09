#include <vector>  // to store the temperatures
#include <map>     // to store sources and sinks (position → temperature)
#pragma once


// The HeatFlow class does the math for how heat moves along the rod.
class HeatFlow
{
private:
    std::vector<float> temperatures;   // current temperature in each section
    float K;                           // constant that controls rate of heat flow
    std::map<int, float> sources;      // fixed temperature sources/sinks

public:
    // Constructor: sets up the rod with initial values
    HeatFlow(float initial_temperature, int number_of_sections, float constant_K, std::map<int, float> sources_and_sinks);

    // Moves the simulation forward one time step
    void tick();

    // Returns all temperatures for printing
    std::vector<float> get_temperatures();
};