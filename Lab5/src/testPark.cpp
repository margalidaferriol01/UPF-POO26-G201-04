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

    unique_ptr<Area> area1Owner =
        make_unique<Area>("Far West", "First area ever created.");
    unique_ptr<Area> area2Owner =
        make_unique<Area>(
            "Mediterranea", "Entrance area, inspired in a small town.");
    unique_ptr<Area> area3Owner =
        make_unique<Area>("Mexico", "Inspired in the mexican culture.");
    Area& area1 = *area1Owner;
    Area& area2 = *area2Owner;
    Area& area3 = *area3Owner;

    Park park1("PortAventura");
    park1.addArea(&area1);
    park1.addArea(&area2);
    park1.addArea(&area3);

    unique_ptr<RollerCoaster> coaster1Owner =
        make_unique<RollerCoaster>("Furious Baco", 25, 2, 8.0, 70.0, 2);
    RollerCoaster& coaster1 = *coaster1Owner;
    area1.addAttraction(std::move(coaster1Owner));

    unique_ptr<RollerCoaster> coaster2Owner =
        make_unique<RollerCoaster>("Shambala", -28, -4, -8.0, 0.0, -1);
    RollerCoaster& coaster2 = *coaster2Owner;
    area1.addAttraction(std::move(coaster2Owner));

    unique_ptr<WaterRide> attraction1Owner =
        make_unique<WaterRide>("Troncs", -10, 0, -5.0, -120.0);
    WaterRide& attraction1 = *attraction1Owner;
    area3.addAttraction(std::move(attraction1Owner));

    unique_ptr<WaterRide> attraction2Owner =
        make_unique<WaterRide>("Super Flume", 30, 3, 10.0, 130.0);
    WaterRide& attraction2 = *attraction2Owner;
    area2.addAttraction(std::move(attraction2Owner));

    unique_ptr<Simulator> simulator1Owner =
        make_unique<Simulator>("Vol espacial", 30, 5, 15.0, "Vol espacial", 8);
    Simulator& simulator1 = *simulator1Owner;
    area2.addAttraction(std::move(simulator1Owner));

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
    cout << "[Start abans de prepare] Furious Baco aturada?: "
         << !coaster1.isRunning() << endl;
    cout << "[Start abans de prepare] Shambala aturada?: "
         << !coaster2.isRunning() << endl;
    cout << "[Start abans de prepare] Troncs aturada?: "
         << !attraction1.isRunning() << endl;
    cout << "[Start abans de prepare] Vol espacial aturat?: "
         << !simulator1.isRunning() << endl;

    // Creem visitors i els associem a tiquets, àrees i parc:
    unique_ptr<Visitor> visitor1Owner = make_unique<Visitor>("Peppa", 86);
    Visitor& visitor1 = *visitor1Owner;
    visitor1.addTicket(&ticket1); // associem dos tiquets al visitant
    visitor1.addTicket(&ticket2);
    // visitor1.moveToArea("Mediterranea");
    visitor1.moveToArea(&area2);
    ticket1.invalidate(); // li invalidem un tiquet

    unique_ptr<Visitor> visitor2Owner = make_unique<Visitor>("Peppo", -93);
    Visitor& visitor2 = *visitor2Owner; // visitor amb edat negativa
    visitor2.addTicket(&ticket3);

    unique_ptr<Visitor> visitor3Owner = make_unique<Visitor>("Peppe", 68);
    Visitor& visitor3 = *visitor3Owner;
    visitor3.addTicket(&ticket4);

    unique_ptr<Visitor> visitor4Owner = make_unique<Visitor>("Pepppi", 2);
    Visitor& visitor4 = *visitor4Owner;
    visitor4.addTicket(&ticket5);
    visitor4.addTicket(&ticket6);

    // Registrem els visitants al parc i comprovem si hi són
    park1.addVisitor(&visitor1);
    park1.addVisitor(&visitor2);
    park1.addVisitor(&visitor3);
    park1.addVisitor(&visitor4);
    cout << "[Park] Rebutja eliminar una àrea amb visitants?: "
         << !park1.removeArea("Mediterranea") << endl;


    // TEST VISITOR / AREA

    cout << endl;
    cout << "===== TEST VISITOR I AREA =====" << endl;

    // comprovam que inicialment no està dins cap àrea
    unique_ptr<Visitor> visitorTestOwner =
        make_unique<Visitor>("TestVisitor", 20);
    Visitor& visitorTest = *visitorTestOwner;

    cout << "[Visitor] Àrea inicial: "
         << (visitorTest.getCurrentArea() == nullptr ? "nullptr" : "error")
         << endl;

    // movem el visitor a Mediterranea
    visitorTest.moveToArea(&area2);

    cout << "[Visitor] Àrea després de moure's: "
         << visitorTest.getCurrentArea()->getName()
         << endl;

    // comprovam que no s'afegeixi dues vegades el mateix visitor
    int visitorsBeforeDuplicate = area2.getVisitorCount();
    area2.addVisitor(&visitorTest);
    cout << "[Area] Evita afegir dues vegades el mateix visitor?: "
         << (area2.getVisitorCount() == visitorsBeforeDuplicate)
         << endl;

    cout << "[Area] Mediterranea conté el visitor?: "
         << area2.containsVisitor(&visitorTest)
         << endl;
    // movem el visitor a Far West
    visitorTest.moveToArea(&area1);

    cout << "[Visitor] Àrea després del segon moviment: "
         << visitorTest.getCurrentArea()->getName()
         << endl;

    cout << "[Area] Far West conté el visitor?: "
         << area1.containsVisitor(&visitorTest)
         << endl;

    cout << "[Area] Mediterranea conté el visitor després de moure'l?: "
         << area2.containsVisitor(&visitorTest)
         << endl;


    // TEST RESERVATION

    cout << endl;
    cout << "===== TEST RESERVATION =====" << endl;

    unique_ptr<Visitor> visitorReservationOwner =
        make_unique<Visitor>("ReservationVisitor", 25);
    Visitor& visitorReservation = *visitorReservationOwner;

    // creem una reserva per Furious Baco
    unique_ptr<Reservation> reservation1 =
        make_unique<Reservation>(1, &visitorReservation, &coaster1);

    visitorReservation.addReservation(std::move(reservation1));

    // comprovam que no es pugui fer una segona reserva activa per la mateixa atracció
    unique_ptr<Reservation> duplicateReservation =
        make_unique<Reservation>(2, &visitorReservation, &coaster1);
    cout << "[Reservation] Rebutja una segona reserva activa per la mateixa atracció?: "
         << !visitorReservation.addReservation(std::move(duplicateReservation))
         << endl;

    // comprovam que les reserves tenguin identificadors únics
    Reservation idCheck1(2000, &visitorReservation, &coaster1);
    Reservation idCheck2(2000, &visitorReservation, &coaster1);
    cout << "[Reservation] Assigna IDs únics?: "
         << (idCheck1.getId() != idCheck2.getId())
         << endl;

    Reservation invalidReservation(99, nullptr, &coaster1);
    cout << "[Reservation] Rebutja una reserva sense visitant?: "
         << !coaster1.addReservation(&invalidReservation) << endl;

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
    cout << "[Attraction] Rebutja eliminar una atracció amb reserves?: "
         << !area1.removeAttraction("Furious Baco") << endl;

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
    unique_ptr<RollerCoaster> rcOwner =
        make_unique<RollerCoaster>("Dragon Khan", 2, 120, 15.0, 110.0, 8);
    RollerCoaster& RC = *rcOwner;
    area1.addAttraction(std::move(rcOwner));

    cout << "[Reservation] Accepta reserves inicialment?: "
         << RC.canAcceptReservation() << endl; // esperat: true

    unique_ptr<Reservation> reservation1ForRC =
        make_unique<Reservation>(101, &visitor1, &RC);
    Reservation* res1 = reservation1ForRC.get();
    visitor1.addReservation(std::move(reservation1ForRC));

    unique_ptr<Reservation> reservation2ForRC =
        make_unique<Reservation>(102, &visitor2, &RC);
    visitor2.addReservation(std::move(reservation2ForRC));

    cout << "[Reservation] Reserves actives (esperat 2): "
         << RC.getActiveReservationCount() << endl;
    cout << "[Reservation] Accepta més reserves estant plena?: "
         << RC.canAcceptReservation() << endl; // esperat: false

    // intentem afegir una 3a reserva quan està plena (no s'hauria d'afegir)
    unique_ptr<Reservation> reservation3ForRC =
        make_unique<Reservation>(103, &visitor3, &RC);
    cout << "[Reservation] Rebutja una reserva amb aforament ple?: "
         << !visitor3.addReservation(std::move(reservation3ForRC)) << endl;
    cout << "[Reservation] Historial després d'intentar superar capacitat (esperat 2): "
         << RC.getReservations().size() << endl;

    // cancel·lem una reserva (ha de quedar a l'historial però canviar l'estat)
    res1->cancel();

    cout << "[Reservation] Reserves actives després de cancel·lar (esperat 1): "
         << RC.getActiveReservationCount() << endl;
    cout << "[Reservation] Mida historial (esperat 2): "
         << RC.getReservations().size() << endl;
    cout << "[Reservation] Torna a acceptar reserves?: "
         << RC.canAcceptReservation() << endl; // esperat: true

    unique_ptr<Reservation> replacementReservation =
        make_unique<Reservation>(104, &visitor3, &RC);
    visitor3.addReservation(std::move(replacementReservation));
    cout << "[Reservation] Reserves actives finals (esperat 2): "
         << RC.getActiveReservationCount() << endl;
    cout << "[Reservation] Historial final total (esperat 3): "
         << RC.getReservations().size() << endl;

     
     // hem intentat instanciar classe attraction per comprovar que dona l'error:
     // Attraction errorAttraction("Rebuliço", 15, 40, 3.5);

    return 0;
}