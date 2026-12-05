#ifndef PARKEVENT_H
#define PARKEVENT_H

#include "Reservable.h"
#include <string>
#include <vector>

class Reservation;

class ParkEvent : public Reservable {
private:
    std::string name;
    std::string date;
    std::string startTime;
    int duration;
    int maxCapacity;
    double price;
    std::vector<Reservation*> reservations;

public:
    ParkEvent(std::string n, std::string d, std::string tim, int dur, int cap, double p);
    
    std::string getName() const;
    std::string getDate() const;
    std::string getStartTime() const;
    int getDuration() const;
    int getMaxCapacity() const override;
    double getPrice() const;

    bool canAcceptReservation() const override;
    bool addReservation(Reservation* r) override;
    std::vector<Reservation*> getReservations() const override;
    int getActiveReservationCount() const override;
    void removeReservation(Reservation* r) override;
};

#endif
