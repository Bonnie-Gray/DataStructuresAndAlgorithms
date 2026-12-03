#include <iostream>
#include "AirportGraph.hpp"

int main() {
    AirportGraph graph;

    if (!graph.loadCSV("airports.csv")) {
        return 1;
    }

    std::cout << "Airport Connectivity and Flight Route Optimization System" << std::endl;
    std::cout << "========================================" << std::endl;

    std::cout << "Total Airports: " << graph.getAirportCount() << std::endl;
    std::cout << "Total Flights: " << graph.getFlightCount() << std::endl;

    std::cout << "========================================" << std::endl;

    graph.connectivityAnalysis();
    
    return 0;
}