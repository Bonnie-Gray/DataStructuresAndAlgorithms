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

    std::string originAirport;
    std::string arrivalAirport;

    std::cout << "Enter origin airport: ";
    std::cin >> originAirport;

    std::cout << "Enter arrival airport: ";
    std::cin >> arrivalAirport;

    graph.optimalRoute(originAirport, arrivalAirport, false);

    //graph.optimalRoute(originAirport, arrivalAirport, true);

    //graph.fewestStops(originAirport, arrivalAirport);

    std::string destinationState;

    std::cout << "\nEnter destination state: ";
    std::cin >> destinationState;

    graph.shortestRoutesToState(originAirport, destinationState);

    return 0;
}