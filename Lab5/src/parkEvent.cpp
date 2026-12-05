#include "ParkEvent.h"
#include "Reservation.h"

ParkEvent::ParkEvent(std::string n, std::string d, std::string tim,
    int dur, int cap, double p)
{
    this->name = n;
    this->date = d;
    this->startTime = tim;
    this->duration = (dur > 0) ? dur : 1;
    this->maxCapacity = (cap > 0) ? cap : 1;
    this->price = (p >= 0) ? p : 0.0;
}


std::string ParkEvent::getName() const{
    return this->name;
}

std::string ParkEvent::getDate() const{
    return this->date;
}

std::string ParkEvent::getStartTime() const{
    return this->startTime;
}

int ParkEvent::getDuration() const{
    return this->duration;
}

int ParkEvent::getMaxCapacity() const{
    return this->maxCapacity;
}

double ParkEvent::getPrice() const{
    return this->price;
}

int ParkEvent::getActiveReservationCount() const{
    int count = 0;

    for (size_t i = 0; i < this->reservations.size(); i++) {
        if (this->reservations.at(i) != nullptr &&
            this->reservations.at(i)->isActive()) {count++;}
    }

    return count;
}

bool ParkEvent::canAcceptReservation() const{
    if(getActiveReservationCount() < this->maxCapacity) return true;
    return false;
}

    
bool ParkEvent::addReservation(Reservation* r){
    if (r == nullptr) {return false;}

    if (!r->isActive()) {return false;}

    if (r->getReservable() != this) {return false;}

    if (!canAcceptReservation()) {return false;}

    for (Reservation* existing : reservations) {
        if (existing != nullptr &&
            existing->getId() == r->getId()) {return false;}
    }

    for (Reservation* existing : reservations) {
        if (existing == r) {return false;}
    }

    reservations.push_back(r);
    return true;
}



std::vector<Reservation*> ParkEvent::getReservations() const{
    return this->reservations;
}

void ParkEvent::removeReservation(Reservation* r){
    for(size_t i = 0; i < this->reservations.size(); i++){
        if(this->reservations.at(i) == r){
            this->reservations.erase(this->reservations.begin() + i);
            return;
        }
    }
}
