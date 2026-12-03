#ifndef FLIGHT_HPP
#define FLIGHT_HPP

#include <string>

class Flight {
public:

    Flight(std::string arrival, int distance, int cost);

    std::string getArrivalAirport() const;
    int getDistance() const;
    int getCost() const;

private: 

    std::string arrivalAirport;
    int distance;
    int cost;

};

#endif