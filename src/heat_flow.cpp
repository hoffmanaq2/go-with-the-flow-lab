#include "../src/heat_flow.hpp"

// Constructor: initialize the rod’s temperatures and sources/sinks
HeatFlow::HeatFlow(float initial_temperature, int number_of_sections, float constant_K, std::map<int, float> sources_and_sinks)
{
    K = constant_K;
    sources = sources_and_sinks;

    // start every section with the same temperature
    for (int i = 0; i < number_of_sections; i++)
    {
        temperatures.push_back(initial_temperature);
    }

    // apply sources/sinks where the user specified
    std::map<int, float>::iterator it;
    for (it = sources.begin(); it != sources.end(); ++it)
    {
        int position = it->first;
        if (position >= 0 && position < number_of_sections)
        {
            temperatures[position] = it->second;
        }
    }
}

// tick(): calculate new temperatures for one time step
void HeatFlow::tick()
{
    std::vector<float> new_temperatures = temperatures;

    for (int i = 1; i < (int)temperatures.size() - 1; i++)
    {
        // don’t update fixed sources/sinks
        if (sources.find(i) == sources.end())
        {
            float left = temperatures[i - 1];
            float middle = temperatures[i];
            float right = temperatures[i + 1];

            // simple diffusion formula
            new_temperatures[i] = middle + K * (left - 2 * middle + right);
        }
    }

    temperatures = new_temperatures;
}

// return current list of temperatures
std::vector<float> HeatFlow::get_temperatures()
{
    return temperatures;
}
