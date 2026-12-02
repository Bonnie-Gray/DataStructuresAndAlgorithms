#ifndef AIRPORT_HPP
#define AIRPORT_HPP

#include <string>
#include <vector>
#include "Flight.hpp"

class Airport {
public:
    Airport(string code, string city, string state);

    std::string getCode() const;
    std::string getCity() const;
    std::string getState() const;

    int getInbound() const;
    int getOutbound() const;
    int getTotalConnections() const;

    const std::vector<Flight>& getFlightlist() const;

    void addFlight(Flight flight);
    void incrementInbound();

private:
    std::string code;
    std::string city;
    std::string state;
    int inbound;
    vector<Flight> flightlist;
}

#endif