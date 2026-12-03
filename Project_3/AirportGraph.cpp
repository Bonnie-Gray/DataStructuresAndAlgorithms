#include "AirportGraph.hpp"
#include <iostream>
#include <fstream>
#include <sstream>
#include <algorithm>
#include <iomanip>
#include <climits>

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

void AirportGraph::dijkstra(int originIndex, bool byCost, std::vector<int>& weights, std::vector<int>& previous) const {
    weights.assign(airportlist.size(), INT_MAX);
    previous.assign(airportlist.size(), -1);

    std::vector<bool> visited(airportlist.size(), false);

    weights[originIndex] = 0;

    while (true) {
        int cur_index = -1;
        int minWeight = INT_MAX;

        for(int i = 0; i < airportlist.size(); i++) {
            if(!visited[i] && weights[i] < minWeight) {
                cur_index = i;
                minWeight = weights[i];
            }
        }
        if (cur_index == -1) {
            break;
        }

        visited[cur_index] = true;

        for (const Flight& flight : airportlist[cur_index].getFlightlist()) {
            int neighbor = findAirport(flight.getArrivalAirport());

            int weight;

            if(byCost) {
                weight = flight.getCost();
            }
            else {
                weight = flight.getDistance();
            }

            if(weights[cur_index] + weight < weights[neighbor]) {
                weights[neighbor] = weights[cur_index] + weight;
                previous[neighbor] = cur_index;
            }
        }
    }
}

std::vector<int> AirportGraph::getPath(int arrivalIndex, const std::vector<int>& previous) const {
    std::vector<int> path;

    int cur_index = arrivalIndex;
    
    while (cur_index != -1) {
        path.push_back(cur_index);
        cur_index = previous[cur_index];
    }
    std::reverse(path.begin(), path.end());

    return path;
}

void AirportGraph::displayPath(const std::vector<int>& path) const {
    int totalDistance = 0;
    int totalCost = 0;

    std::cout << "Path: ";

    for (int i = 0; i < path.size(); i++) {
        std::cout <<airportlist[path[i]].getCode();

        if(i + 1 < path.size()) {
            std::cout << " -> ";

            std::string arrivalAirport = airportlist[path[i + 1]].getCode();
        
            for(const Flight& flight : airportlist[path[i]].getFlightlist()) {
                if (flight.getArrivalAirport() == arrivalAirport) {
                    totalDistance += flight.getDistance();
                    totalCost += flight.getCost();

                    break;
                }
            }
        }
    }
    std::cout << std::endl;
    std::cout << "Total Distance: " << totalDistance << " miles" << std::endl;
    std::cout << "Total Cost: $" << totalCost << std::endl;
}

void AirportGraph::optimalRoute(std::string originAirport, std::string arrivalAirport, bool byCost) const {
    int originIndex = findAirport(originAirport);
    int arrivalIndex = findAirport(arrivalAirport);

    if( originIndex == -1 || arrivalIndex == -1) {
        std::cout << "Invalid airport code." << std::endl;
        return;
    }

    if (originIndex == arrivalIndex) {
        std::cout << "Origin and arrival airports must be different." << std::endl;
        return;
    }
    std::vector<int> weights;
    std::vector<int> previous;

    dijkstra(originIndex, byCost, weights, previous);

    if (byCost) {
        std::cout << "\nCheapest route from ";
    } else {
        std::cout << "\nShortest route from ";
    }
    
    std::cout <<originAirport << " to " << arrivalAirport << ":" << std::endl;

    if (weights[arrivalIndex] == INT_MAX) {
        std::cout << "No route exists." << std::endl;
        return;
    }

    std::vector<int> path = getPath(arrivalIndex, previous);

    displayPath(path);
}