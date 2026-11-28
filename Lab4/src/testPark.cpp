#include <iostream>
#include <string>
#include <memory>
#include <vector>

#include "Area.h"
#include "Park.h"
#include "Ticket.h"
#include "Visitor.h"
#include "WaterRide.h"
#include "Simulator.h"
#include "RollerCoaster.h"
#include "Reservation.h"

using namespace std;

int main() {
    cout << boolalpha; // mostra els valors booleans com 'true' / 'false' en lloc de 1 / 0

    // Instanciacions i modificacions (labs anteriors):
    Park park1("PortAventura");

    Area area1("Far West", "First area ever created.");
    Area area2("Mediterranea", "Entrance area, inspired in a small town.");
    Area area3("Mexico", "Inspired in the mexican culture.");

    RollerCoaster coaster1("Furious Baco", 25, 2, 8.0, 70.0, 2);
    RollerCoaster coaster2("Shambala", -28, -4, -8.0, 0.0, -1);
    WaterRide attraction1("Troncs", -10, 0, -5.0, -120.0);
    WaterRide attraction2("Super Flume", 30, 3, 10.0, 130.0);
    Simulator simulator1("Vol espacial", 30, 5, 15.0, "Vol espacial", 8);

    park1.addArea(&area1);
    park1.addArea(&area2);
    park1.addArea(&area3);

    area1.addAttraction(&coaster1);
    area1.addAttraction(&coaster2);

    area2.addAttraction(&attraction2);
    area2.addAttraction(&simulator1);

    area3.addAttraction(&attraction1);

    // Creem tiquets:
    Ticket ticket1(1, 8);
    Ticket ticket2(2, 12);
    Ticket ticket3(3, 12);
    Ticket ticket4(4, 10);
    Ticket ticket5(5, -11);
    Ticket ticket6(6, 15);

    // Engeguem atraccions excepte attraction2:
    coaster1.start();
    coaster2.start();
    attraction1.start();
    simulator1.start();

    // Creem visitors i els associem a tiquets, àrees i parc:
    Visitor visitor1("Peppa", 86);
    visitor1.addTicket(&ticket1); // associem dos tiquets al visitant
    visitor1.addTicket(&ticket2);
    // visitor1.moveToArea("Mediterranea");
    visitor1.moveToArea(&area2);
    ticket1.invalidate(); // li invalidem un tiquet

    Visitor visitor2("Peppo", -93); // visitor amb edat negativa
    visitor2.addTicket(&ticket3);

    Visitor visitor3("Peppe", 68);
    visitor3.addTicket(&ticket4);

    Visitor visitor4("Pepppi", 2);
    visitor4.addTicket(&ticket5);
    visitor4.addTicket(&ticket6);

    // Registrem els visitants al parc i comprovem si hi són
    park1.addVisitor(&visitor1);
    park1.addVisitor(&visitor2);
    park1.addVisitor(&visitor3);
    park1.addVisitor(&visitor4);


    // TEST VISITOR / AREA

    cout << endl;
    cout << "===== TEST VISITOR I AREA =====" << endl;

    // comprovam que inicialment no està dins cap àrea
    Visitor visitorTest("TestVisitor", 20);

    cout << "[Visitor] Àrea inicial: "
         << (visitorTest.getCurrentArea() == nullptr ? "nullptr" : "error")
         << endl;

    // movem el visitor a Mediterranea
    visitorTest.moveToArea(&area2);

    cout << "[Visitor] Àrea després de moure's: "
         << visitorTest.getCurrentArea()->getName()
         << endl;

    cout << "[Area] Mediterranea conté el visitor?: "
         << area2.hasVisitor("TestVisitor")
         << endl;

    // movem el visitor a Far West
    visitorTest.moveToArea(&area1);

    cout << "[Visitor] Àrea després del segon moviment: "
         << visitorTest.getCurrentArea()->getName()
         << endl;

    cout << "[Area] Far West conté el visitor?: "
         << area1.hasVisitor("TestVisitor")
         << endl;

    cout << "[Area] Mediterranea conté el visitor després de moure'l?: "
         << area2.hasVisitor("TestVisitor")
         << endl;


    // TEST RESERVATION

    cout << endl;
    cout << "===== TEST RESERVATION =====" << endl;

    Visitor visitorReservation("ReservationVisitor", 25);

    // creem una reserva per Furious Baco
    unique_ptr<Reservation> reservation1 =
        make_unique<Reservation>(1, &visitorReservation, &coaster1);

    visitorReservation.addReservation(std::move(reservation1));

    cout << "[Reservation] Nombre de reserves: "
        << visitorReservation.getReservations().size()
        << endl;

    cout << "[Reservation] Reserves actives: "
        << visitorReservation.getActiveReservationsCount()
        << endl;

    cout << "[Reservation] Té reserva activa per Furious Baco?: "
        << visitorReservation.hasActiveReservation(&coaster1)
        << endl;

    // cancel·lam la reserva
    visitorReservation.getReservations().at(0)->cancel();

    cout << "[Reservation] Reserves actives després de cancel·lar: "
        << visitorReservation.getActiveReservationsCount()
        << endl;

    cout << "[Reservation] Té reserva activa per Furious Baco després de cancel·lar?: "
        << visitorReservation.hasActiveReservation(&coaster1)
        << endl;
        

    // TEST ATTRACTION ABSTRACTA, POLIMORFISME PREPARE() I RESERVATION

    cout << endl;
    cout << "===== TEST ATTRACTION POLIMORFISME I RESERVATION =====" << endl;

    //aturem totes les atraccions
    coaster1.stop();
    attraction2.stop();
    simulator1.stop();

    //creem vector d'atraccions per comprovar el polimorfisme en temps d'execució
    vector<Attraction*> attractions = {&coaster1, &attraction2, &simulator1};

    for (Attraction* attr : attractions) {
        attr->prepare(); // crida a prepare() i start() de cada subclasse
        attr->start();
        cout << "[Polimorfisme] " << attr->getName()
             << " preparada i running?: " << attr->isRunning() << endl;
    }

    // comprovem gestió de reserves amb una atracció nova:
    RollerCoaster RC("Dragon Khan", 2, 120, 15.0, 110.0, 8);

    Reservation res1(101, &visitor1, &RC);
    Reservation res2(102, &visitor2, &RC);
    Reservation res3(103, &visitor3, &RC);

    cout << "[Reservation] Accepta reserves inicialment?: "
         << RC.canAcceptReservation() << endl; // esperat: true

    RC.addReservation(&res1);
    RC.addReservation(&res2);

    cout << "[Reservation] Reserves actives (esperat 2): "
         << RC.getActiveReservationCount() << endl;
    cout << "[Reservation] Accepta més reserves estant plena?: "
         << RC.canAcceptReservation() << endl; // esperat: false

    // intentem afegir una 3a reserva quan està plena (no s'hauria d'afegir)
    RC.addReservation(&res3);
    cout << "[Reservation] Historial després d'intentar superar capacitat (esperat 2): "
         << RC.getReservations().size() << endl;

    // cancel·lem una reserva (ha de quedar a l'historial però canviar l'estat)
    res1.cancel();

    cout << "[Reservation] Reserves actives després de cancel·lar (esperat 1): "
         << RC.getActiveReservationCount() << endl;
    cout << "[Reservation] Mida historial (esperat 2): "
         << RC.getReservations().size() << endl;
    cout << "[Reservation] Torna a acceptar reserves?: "
         << RC.canAcceptReservation() << endl; // esperat: true

    RC.addReservation(&res3);
    cout << "[Reservation] Reserves actives finals (esperat 2): "
         << RC.getActiveReservationCount() << endl;
    cout << "[Reservation] Historial final total (esperat 3): "
         << RC.getReservations().size() << endl;

    return 0;
}