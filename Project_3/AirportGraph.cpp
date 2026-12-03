#include "AirportGraph.hpp"
#include <iostream>
#include <fstream>
#include <sstream>
#include <algorithm>
#include <iomanip>

int AirportGraph::findAirport(std::string code) const {
    for (int i = 0; i < airportlist.size(); i++) {
        if (airportlist[i].getCode() == code) {
            return i;
        }
    }
    return -1;
}

void AirportGraph::addAirport(std::string code, std::string city, std::string state) {
    if(!isValidAirport(code)) {
        airportlist.push_back(Airport(code, city, state));
    }
}

void AirportGraph::addFlight(std::string originAirport, std::string arrivalAirport, int distance, int cost) {
    int originIndex = findAirport(originAirport);
    int arrivalIndex = findAirport(arrivalAirport);
    
    if(originIndex == -1 || arrivalIndex == -1) {
        return;
    }

    Flight flight(arrivalAirport, distance, cost);

    airportlist[originIndex].addFlight(flight);
    airportlist[arrivalIndex].incrementInbound();
}

bool AirportGraph::loadCSV(std::string filename) {
    std::ifstream file(filename);

    if(!file.is_open()) {
        std::cout << "Error opening " << filename << std::endl;
        return false;
    }

    std::string line;

    getline(file, line);

    while(getline(file, line)) {
        std::stringstream ss(line);

        std::string originAirport, arrivalAirport;
        std::string originCity, originState;
        std::string arrivalCity, arrivalState;
        std::string distance, cost;

        getline(ss, originAirport, ',');
        getline(ss, arrivalAirport, ',');
        getline(ss, originCity, ',');
        getline(ss, originState, ',');
        getline(ss, arrivalCity, ',');
        getline(ss, arrivalState, ',');
        getline(ss, distance, ',');
        getline(ss, cost, ',');

        addAirport(originAirport, originCity, originState);
        addAirport(arrivalAirport, arrivalCity, arrivalState);

        addFlight(originAirport, arrivalAirport, std::stoi(distance), std::stoi(cost));
    }

    file.close();

    return true;
}

bool AirportGraph::isValidAirport(std::string code) const {
    return findAirport(code) != -1;
}

int AirportGraph::getAirportCount() const {
    return airportlist.size();
}

int AirportGraph::getFlightCount() const {
    int total = 0;

    for (int i = 0; i < airportlist.size(); i++){
        total += airportlist[i].getOutbound();
    }
    
    return total;
}

bool AirportGraph::compareConnections(const Airport& a, const Airport& b) {
    if (a.getTotalConnections() == b.getTotalConnections()) {
        return a.getCode() < b.getCode();
    }
    return a.getTotalConnections() > b.getTotalConnections();
}

void AirportGraph::connectivityAnalysis() const {
    std::vector<Airport> sortedAirportlist = airportlist;

    std::sort(sortedAirportlist.begin(), sortedAirportlist.end(), compareConnections);

        std::cout << "\nAirport Connectivity Analysis\n";
    std::cout << "============================================\n";

    std::cout << std::left
              << std::setw(12) << "Airport"
              << std::setw(12) << "Inbound"
              << std::setw(12) << "Outbound"
              << std::setw(8) << "Total"
              << std::endl;
    for (int i = 0; i < sortedAirportlist.size(); i++) {
    std::cout << std::setw(12) << sortedAirportlist[i].getCode()
              << std::setw(12) << sortedAirportlist[i].getInbound()
              << std::setw(12) << sortedAirportlist[i].getOutbound()
              << std::setw(8) << sortedAirportlist[i].getTotalConnections()
              << std::endl;
    }
}