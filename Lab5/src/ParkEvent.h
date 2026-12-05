#ifndef PARKEVENT_H
#define PARKEVENT_H

#include <Reservable.h>
#include <string>

class Reservation {};

class ParkEvent: public Reservable{
    private:
        string name;
        string date;
        string startTime;
        int duration;
        int maxCapacity;
        double price;
        std::vector <Reservation> reservations;
    public:
        ParkEvent(string n, string d, string tim, int dur,
        int cap, double p);
        string getName();
        string getDate();
        string getStartTime();
        int getDuration();
        int getMaxCapacity();
        double getPrice();
        bool canAcceptReservation();
        bool addReservation(Reservation r);
        std::vector <Reservation> getReservations();
        int getActiveReservationCount();
};