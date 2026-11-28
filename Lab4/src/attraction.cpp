#include "Attraction.h"
#include "Visitor.h"
#include "Reservation.h"

Attraction::Attraction(string n, int cap, int dur, double price) {
    this->name = n;
    this->maxCapacity = (cap > 0) ? cap : 1;
    this->duration = (dur > 0) ? dur : 1;
    this->price = (price >= 0.0) ? price : 0.0;
    this->running = false; //comença aturada per defecte
}


//GETERS
string Attraction::getName() const {
    return this->name;
}

int Attraction::getMaxCapacity() const {
    return this->maxCapacity;
}

int Attraction::getDuration() const {
    return this->duration;
}

double Attraction::getPrice() const {
    return this->price;
}

bool Attraction::isPrepared() const {
    if(this->prepared == true) return true;
    else return false;
}


//SETTERS
void Attraction::setMaxCapacity(int cap) {
    if (cap > 0) {
        this->maxCapacity = cap;
    }
}

void Attraction::setDuration(int dur) {
    if (dur > 0) {
        this->duration = dur;
    }
}

void Attraction::setPrice(double price) {
    if (price >= 0.0) {
        this->price = price;
    }
}

void Attraction::start() {
    // verifiquem que estigui preparada abans d'iniciar-la
    if(this->prepared == true){
        this->running = true;
    }
}

void Attraction::stop() {
    // posem valors running i prepared a fals
    this->running = false;
    this->prepared = false;
}

bool Attraction::isRunning() const {
    return this->running;
}

void Attraction::setPrepare(bool b){
    this->prepared = b;
}

void Attraction::addVisitor(Visitor* visitor)
{
    if (visitor == nullptr) {
        return;
    }

    for (const auto& v : visitors) {
        if (v == visitor) {
            return;
        }
    }

    visitors.push_back(visitor);
}

bool Attraction::removeVisitor(Visitor* visitor)
{
    for (auto it = visitors.begin(); it != visitors.end(); ++it) {
        if (*it == visitor) {
            visitors.erase(it);
            return true;
        }
    }

    return false;
}

vector<Reservation*> Attraction::getReservations(){
    return this->reservations;
}

int Attraction::getActiveReservationCount() const{
    int count = 0;
    for(Reservation* r : reservations){
        //comprovem que estigui activa i que apunta a algun lloc
        if(r != nullptr && r->getStatus()) count++; // sumem 1 al comptador
    }
    return count;
}

int Attraction::getReservationCount() const{
    // retornem la mida del vector reservations de l'atracció
    return this->reservations.size(); 
}

int Attraction::getCancelledReservationCount() const{
    int count = 0;
    for(Reservation* r : reservations){
        //comprovem que estigui inactiva i que apunta a algun lloc
        if(r != nullptr && r->getStatus() == false) count++; // sumem 1 al comptador
    }
    return count;
}

bool Attraction::canAcceptReservation(){
    // comprovem si el número de reserves actives és menor que la capacitat màx.
    if(getMaxCapacity() > this->getActiveReservationCount()) return true;
    else return false;
}

void Attraction::addReservation(Reservation* r){

    if(r != nullptr) return; // comprovem que el punter apunti a algun lloc

    if(r->getStatus() && r->getAttraction() == this // fem comprovacions
        && getMaxCapacity() > this->getActiveReservationCount()){
            // comprovem que r ja no sigui al vector reservations
            for (Reservation* existing : this->reservations){
                if (existing == r) return; 
            }
            // si passa totes les comprovacions, afegim la reserva
            this->reservations.push_back(r);
    }
}

void Attraction::removeReservation(Reservation* r){
    for (Reservation* existing : this->reservations){
        if (existing == r) existing->cancel(); //canviem estat de la reserva
    }
}