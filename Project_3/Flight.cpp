#include "Flight.hpp"

Flight::Flight(std::string ArrivalAirport, int Distance, int Cost) 
    : arrivalAirport(ArrivalAirport), distance(Distance), cost(Cost) {

}

std::string Flight::getArrivalAirport() const {
    return arrivalAirport;
}

int Flight::getDistance() const {
    return distance;
}

int Flight::getCost() const {
    return cost;
}