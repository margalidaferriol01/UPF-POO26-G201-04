#pragma once // directiva que serveix per evitar que el .h 
             // s'inclogui més d'una vegada en un .cpp durant la compilació

#include <vector>

class Reservation;

class Reservable {
    public:
        virtual ~Reservable() = default;
        virtual int getMaxCapacity() const = 0;
        virtual bool canAcceptReservation() const = 0;
        virtual bool addReservation(Reservation* r) = 0;
        virtual std::vector <Reservation*> getReservations() const = 0;
        virtual int getActiveReservationCount() const = 0;
        virtual void removeReservation(Reservation* r) = 0;
};