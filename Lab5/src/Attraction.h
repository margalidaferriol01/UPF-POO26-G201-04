#ifndef ATTRACTION_H
#define ATTRACTION_H

#include <string>
#include <vector>
#include <memory>

#include "Reservable.h"

using namespace std;

class Visitor; // afegim la classe Visitor per així no haver d'incloure el .h corresponent
class Reservation;
class Attraction : public Reservable {
private:
    string name;
    int maxCapacity;
    int duration;
    double price;
    bool running;
    bool prepared;
    vector<Visitor*> visitors;
    vector<Reservation*> reservations;

protected:
    void setPrepare(bool b);

public:

    Attraction(string n, int cap, int dur, double price);

    //getters
    string getName() const;
    int getMaxCapacity() const;
    int getDuration() const;
    double getPrice() const;
    bool isPrepared() const;

    //setters
    void setMaxCapacity(int cap);
    void setDuration(int dur);
    void setPrice(double price);

    void start();
    void stop();
    bool isRunning() const;

    // mètode abstracte (prepare)
    virtual void prepare() = 0;
    virtual ~Attraction() = default; // destructor

    void addVisitor(Visitor* visitor);
    bool removeVisitor(Visitor* visitor);

    vector<Reservation*> getReservations() const;
    int getActiveReservationCount() const;
    int getReservationCount() const;
    int getCancelledReservationCount() const;
    bool canAcceptReservation() const;
    bool addReservation(Reservation* r);
    void removeReservation(Reservation* r);
};

#endif