#ifndef PARK_H
#define PARK_H

#include "Area.h"
#include "Visitor.h"

#include <vector>
#include <string>

class ParkEvent;
class Reservable;

using namespace std;

class Park {
private:
    string name;
    vector<Area*> areas;
    vector<Visitor*> visitors;
    vector<ParkEvent*> events;

public:
    Park(string name);
    ~Park();

    string getName() const;
    void setName(string name);

    void addArea(Area* area);
    bool removeArea(string name);

    void addVisitor(Visitor* visitor);
    bool removeVisitor(Visitor* visitor);

    int getTotalAttractions();
    bool isVisitorRegistered(string name);

    // gestió d'esdeveniments
    void addEvent(ParkEvent* event);
    bool removeEvent(ParkEvent* event);
    vector<ParkEvent*> getEvents() const;
    int getEventCount() const;
    bool hasEvent(string name) const;

    // gestió d'elements reservables
    vector<Reservable*> getReservableElements() const;
    int getTotalActiveReservations() const;
};

#endif