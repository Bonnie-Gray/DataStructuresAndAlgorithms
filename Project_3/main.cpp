#include <iostream>
#include "AirportGraph.hpp"

int main() {

    AirportGraph graph;

    if (!graph.loadCSV("airports.csv")) {
        return 1;
    }

    std::cout << "Airport Connectivity and Flight Route Optimization System"
              << std::endl;
    std::cout << "========================================" << std::endl;
    std::cout << "Total Airports: " << graph.getAirportCount() << std::endl;
    std::cout << "Total Flights: " << graph.getFlightCount() << std::endl;
    std::cout << "========================================" << std::endl;

    graph.connectivityAnalysis();

    std::string originAirport;
    std::string arrivalAirport;
    std::string arrivalState;

    std::cout << "\nEnter origin airport: ";
    std::cin >> originAirport;

    std::cout << "Enter arrival airport: ";
    std::cin >> arrivalAirport;

    graph.optimalRoute(originAirport, arrivalAirport, false);

    graph.optimalRoute(originAirport, arrivalAirport, true);

    graph.fewestStops(originAirport, arrivalAirport);

    std::cout << "\nEnter destination state (2-letter abbreviation): ";
    std::cin >> arrivalState;

    graph.shortestRoutesToState(originAirport, arrivalState);

    return 0;
}