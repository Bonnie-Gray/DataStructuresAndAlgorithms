#include "Airport.hpp"

Airport::Airport(std::string Code, std::string City, std::string State)
    : code(Code), city(City), state(State), inbound(0) {

}

std::string Airport::getCode() const {
    return code;
}

std::string Airport::getCity() const {
    return city;
}

std::string Airport::getState() const {
    return state;
}

int Airport::getInbound() const {
    return inbound;
}

int Airport::getOutbound() const {
    return flightlist.size();
}

int Airport::getTotalConnections() const {
    return inbound + flightlist.size();
}

const std::vector<Flight>& Airport::getFlightlist() const {
    return flightlist;
}

void Airport::addFlight(Flight flight) {
    flightlist.push_back(flight);
}

void Airport::IncrementInbound() {
    inbound++;
}