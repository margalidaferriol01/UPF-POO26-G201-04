#ifndef RESERVATION_H
#define RESERVATION_H

#include <set>

class Visitor;
class Reservable;

class Reservation {
private:
    int id;
    bool status; // true = actiu, false = cancel·lat
    Visitor* visitor;
    Reservable* reservable;

    static std::set<int> usedIds;
    static int nextAutoId;

public:
    Reservation(int id, Visitor* v, Reservable* r);

    int getId() const;
    bool getStatus() const;
    void cancel();
    bool isActive() const;
    Visitor* getVisitor() const;
    Reservable* getReservable() const;
};

#endif