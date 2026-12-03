#ifndef AIRPORTGRAPH_HPP
#define AIRPORTGRAPH_HPP

#include <string>
#include <vector>
#include "Airport.hpp"

class AirportGraph {
public:

    void addAirport(std::string code, std::string city, std::string state);
    void addFlight(std::string originAirport, std::string arrivalAirport, int distance, int cost);

    bool loadCSV(std::string filename);
    bool isValidAirport(std::string code) const;

    int getAirportCount() const;
    int getFlightCount() const;

    void connectivityAnalysis() const;

    void optimalRoute(std::string originAirport, std::string arrivalAirport, bool byCost) const;

    void fewestStops(std::string originAirport, std::string arrivalAirport) const;

    void shortestRoutesToState(std::string originAirport, std::string arrivalState) const;

private:

    std::vector<Airport> airportlist;

    int findAirport(std::string code) const;

    static bool compareConnections(const Airport& a, const Airport& b);

    void dijkstra(int originIndex, bool byCost, std::vector<int>& weightlist, std::vector<int>& previous) const;
    std::vector<int> getPath(int arrivalIndex, const std::vector<int>& previous) const;
    void displayPath(const std::vector<int>& path) const;

    void getAllPaths(int cur_index, int originIndex, const std::vector<std::vector<int>>& previous, std::vector<int>& path, std::vector<std::vector<int>>& pathlist) const;
    void getPathTotals(const std::vector<int>& path, int& totalDistance, int& totalCost) const;
    void sortPaths(std::vector<std::vector<int>>& pathlist, bool byCost) const;
};

#endif