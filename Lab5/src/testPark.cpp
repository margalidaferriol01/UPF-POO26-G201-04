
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
#include "ParkEvent.h"

using namespace std;

int main() {
    cout << boolalpha;

    // =========================================================
    // 1. CREACIÓ DEL PARC I DE LES ÀREES
    // =========================================================

    unique_ptr<Area> area1Owner =
        make_unique<Area>("Far West", "First area ever created.");
    unique_ptr<Area> area2Owner =
        make_unique<Area>("Mediterranea", "Entrance area, inspired in a small town.");
    unique_ptr<Area> area3Owner =
        make_unique<Area>("Mexico", "Inspired in the mexican culture.");

    Area& area1 = *area1Owner;
    Area& area2 = *area2Owner;
    Area& area3 = *area3Owner;

    Park park1("PortAventura");
    park1.addArea(&area1);
    park1.addArea(&area2);
    park1.addArea(&area3);

    // =========================================================
    // 2. CREACIÓ DELS ESDEVENIMENTS
    // =========================================================

    unique_ptr<ParkEvent> event1Owner =
        make_unique<ParkEvent>("Concert", "10/12/2026", "18:00", 60, 2, 15.0);
    ParkEvent& event1 = *event1Owner;

    unique_ptr<ParkEvent> event2Owner =
        make_unique<ParkEvent>("Halloween", "31/10/2026", "20:00", 90, 50, 20.0);
    ParkEvent& event2 = *event2Owner;

    park1.addEvent(&event1);
    park1.addEvent(&event2);

    // =========================================================
    // 3. CREACIÓ DE LES ATRACCIONS
    // =========================================================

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

    unique_ptr<RollerCoaster> rcOwner =
        make_unique<RollerCoaster>("Dragon Khan", 2, 120, 15.0, 110.0, 8);
    RollerCoaster& RC = *rcOwner;
    area1.addAttraction(std::move(rcOwner));

    // =========================================================
    // 4. CREACIÓ DELS TICKETS
    // =========================================================

    Ticket ticket1(1, 8);
    Ticket ticket2(2, 12);
    Ticket ticket3(3, 12);
    Ticket ticket4(4, 10);
    Ticket ticket5(5, -11);
    Ticket ticket6(6, 15);

    // =========================================================
    // 5. CREACIÓ DELS VISITANTS
    // =========================================================

    unique_ptr<Visitor> visitor1Owner = make_unique<Visitor>("Peppa", 86);
    Visitor& visitor1 = *visitor1Owner;
    visitor1.addTicket(&ticket1);
    visitor1.addTicket(&ticket2);
    visitor1.moveToArea(&area2);
    ticket1.invalidate();

    unique_ptr<Visitor> visitor2Owner = make_unique<Visitor>("Peppo", -93);
    Visitor& visitor2 = *visitor2Owner;
    visitor2.addTicket(&ticket3);

    unique_ptr<Visitor> visitor3Owner = make_unique<Visitor>("Peppe", 68);
    Visitor& visitor3 = *visitor3Owner;
    visitor3.addTicket(&ticket4);

    unique_ptr<Visitor> visitor4Owner = make_unique<Visitor>("Pepppi", 2);
    Visitor& visitor4 = *visitor4Owner;
    visitor4.addTicket(&ticket5);
    visitor4.addTicket(&ticket6);

    unique_ptr<Visitor> visitorTestOwner =
        make_unique<Visitor>("TestVisitor", 20);
    Visitor& visitorTest = *visitorTestOwner;

    unique_ptr<Visitor> visitorReservationOwner =
        make_unique<Visitor>("ReservationVisitor", 25);
    Visitor& visitorReservation = *visitorReservationOwner;

    unique_ptr<Visitor> visitorEvent1Owner =
        make_unique<Visitor>("VisitorEvent1", 25);
    Visitor& visitorEvent1 = *visitorEvent1Owner;

    unique_ptr<Visitor> visitorEvent2Owner =
        make_unique<Visitor>("VisitorEvent2", 30);
    Visitor& visitorEvent2 = *visitorEvent2Owner;

    unique_ptr<Visitor> visitorEvent3Owner =
        make_unique<Visitor>("VisitorEvent3", 35);
    Visitor& visitorEvent3 = *visitorEvent3Owner;

    park1.addVisitor(&visitor1);
    park1.addVisitor(&visitor2);
    park1.addVisitor(&visitor3);
    park1.addVisitor(&visitor4);

    // =========================================================
    // 6. TESTS DE VISITANTS I ÀREES
    // =========================================================

    cout << endl;
    cout << "===== TEST VISITOR I AREA =====" << endl;

    cout << "[Visitor] Àrea inicial: "
         << (visitorTest.getCurrentArea() == nullptr ? "nullptr" : "error")
         << endl;

    visitorTest.moveToArea(&area2);

    cout << "[Visitor] Àrea després de moure's: "
         << visitorTest.getCurrentArea()->getName() << endl;

    int visitorsBeforeDuplicate = area2.getVisitorCount();
    area2.addVisitor(&visitorTest);

    cout << "[Area] Evita afegir dues vegades el mateix visitor?: "
         << (area2.getVisitorCount() == visitorsBeforeDuplicate) << endl;

    cout << "[Area] Mediterranea conté el visitor?: "
         << area2.containsVisitor(&visitorTest) << endl;

    visitorTest.moveToArea(&area1);

    cout << "[Visitor] Àrea després del segon moviment: "
         << visitorTest.getCurrentArea()->getName() << endl;

    cout << "[Area] Far West conté el visitor?: "
         << area1.containsVisitor(&visitorTest) << endl;

    cout << "[Area] Mediterranea conte el visitor després de moure'l?: "
         << area2.containsVisitor(&visitorTest) << endl;

    cout << "[Park] Rebutja eliminar una àrea amb visitants?: "
         << !park1.removeArea("Mediterranea") << endl;

    // =========================================================
    // 7. TESTS D'ESTAT I POLIMORFISME DE LES ATRACCIONS
    // =========================================================

    cout << endl;
    cout << "===== TEST ESTAT I POLIMORFISME D'ATRACCIONS =====" << endl;

    coaster1.start();
    coaster2.start();
    attraction1.start();
    simulator1.start();

    cout << "[Start abans de prepare] Furious Baco aturada?: "
         << !coaster1.isRunning() << endl;
    cout << "[Start abans de prepare] Shambala aturada?: "
         << !coaster2.isRunning() << endl;
    cout << "[Start abans de prepare] Troncs aturat?: "
         << !attraction1.isRunning() << endl;
    cout << "[Start abans de prepare] Vol espacial aturat?: "
         << !simulator1.isRunning() << endl;

    coaster1.stop();
    attraction2.stop();
    simulator1.stop();

    vector<Attraction*> attractions = {&coaster1, &attraction2, &simulator1};

    for (Attraction* attr : attractions) {
        attr->prepare();
        attr->start();
        cout << "[Polimorfisme] " << attr->getName()
             << " preparada i running?: " << attr->isRunning() << endl;
    }

    // =========================================================
    // 8. TESTS DE RESERVES D'ATRACCIONS
    // =========================================================

    cout << endl;
    cout << "===== TEST DE RESERVES D'ATRACCIONS =====" << endl;

    unique_ptr<Reservation> reservation1 =
        make_unique<Reservation>(1, &visitorReservation, &coaster1);
    visitorReservation.addReservation(std::move(reservation1));

    unique_ptr<Reservation> duplicateReservation =
        make_unique<Reservation>(2, &visitorReservation, &coaster1);

    cout << "[Reservation] Rebutja una segona reserva activa per la mateixa atracció?: "
         << !visitorReservation.addReservation(std::move(duplicateReservation))
         << endl;

    Reservation idCheck1(2000, &visitorReservation, &coaster1);
    Reservation idCheck2(2000, &visitorReservation, &coaster1);

    cout << "[Reservation] Assigna IDs únics?: "
         << (idCheck1.getId() != idCheck2.getId()) << endl;

    Reservation invalidReservation(99, nullptr, &coaster1);

    cout << "[Reservation] Rebutja una reserva sense visitant?: "
         << !coaster1.addReservation(&invalidReservation) << endl;

    cout << "[Reservation] Nombre de reserves del visitor: "
         << visitorReservation.getReservations().size() << endl;

    cout << "[Reservation] Reserves actives del visitor: "
         << visitorReservation.getActiveReservationsCount() << endl;

    cout << "[Reservation] Té reserva activa per Furious Baco?: "
         << visitorReservation.hasActiveReservation(&coaster1) << endl;

    cout << "[Attraction] Rebutja eliminar una atracció amb reserves?: "
     << !area1.removeAttraction("Furious Baco") << endl;

     visitorReservation.getReservations().at(0)->cancel();

     cout << "[Reservation] Reserves actives després de cancel·lar: "
          << visitorReservation.getActiveReservationsCount() << endl;

     cout << "[Reservation] Té reserva activa després de cancel·lar?: "
          << visitorReservation.hasActiveReservation(&coaster1) << endl;

    // Proves de capacitat i historial amb Dragon Khan

    cout << "[Reservation] Accepta reserves inicialment?: "
         << RC.canAcceptReservation() << endl;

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
         << RC.canAcceptReservation() << endl;

    unique_ptr<Reservation> reservation3ForRC =
        make_unique<Reservation>(103, &visitor3, &RC);

    cout << "[Reservation] Rebutja una reserva amb aforament ple?: "
         << !visitor3.addReservation(std::move(reservation3ForRC)) << endl;

    cout << "[Reservation] Historial després d'intentar superar capacitat (esperat 2): "
         << RC.getReservations().size() << endl;

    res1->cancel();

    cout << "[Reservation] Reserves actives després de cancel·lar (esperat 1): "
         << RC.getActiveReservationCount() << endl;
    cout << "[Reservation] Mida historial (esperat 2): "
         << RC.getReservations().size() << endl;
    cout << "[Reservation] Torna a acceptar reserves?: "
         << RC.canAcceptReservation() << endl;

    unique_ptr<Reservation> replacementReservation =
        make_unique<Reservation>(104, &visitor3, &RC);
    visitor3.addReservation(std::move(replacementReservation));

    cout << "[Reservation] Reserves actives finals (esperat 2): "
         << RC.getActiveReservationCount() << endl;
    cout << "[Reservation] Historial final total (esperat 3): "
         << RC.getReservations().size() << endl;

    // =========================================================
    // 9. TESTS DE GESTIÓ D'ESDEVENIMENTS DEL PARK
    // =========================================================

    cout << endl;
    cout << "===== TEST PARK EVENTS =====" << endl;

    cout << "[Park] Nombre d'esdeveniments (esperat 2): "
         << park1.getEventCount() << endl;

    cout << "[Park] Té el Concert?: "
         << park1.hasEvent("Concert") << endl;

    cout << "[Park] Té Halloween?: "
         << park1.hasEvent("Halloween") << endl;

    park1.addEvent(&event1);

    cout << "[Park] Evita afegir dues vegades el mateix esdeveniment?: "
         << (park1.getEventCount() == 2) << endl;

    // =========================================================
    // 10. TESTS DE RESERVES D'ESDEVENIMENTS
    // =========================================================

    cout << endl;
    cout << "===== TEST RESERVATION PARK EVENTS =====" << endl;

    unique_ptr<Reservation> eventReservation1 =
        make_unique<Reservation>(201, &visitorEvent1, &event1);

    unique_ptr<Reservation> eventReservation2 =
        make_unique<Reservation>(202, &visitorEvent2, &event1);

    cout << "[ParkEvent] Primera reserva acceptada?: "
         << visitorEvent1.addReservation(std::move(eventReservation1)) << endl;

    cout << "[ParkEvent] Segona reserva acceptada?: "
         << visitorEvent2.addReservation(std::move(eventReservation2)) << endl;

    cout << "[ParkEvent] Reserves actives (esperat 2): "
         << event1.getActiveReservationCount() << endl;

    cout << "[ParkEvent] Accepta més reserves estant ple?: "
         << event1.canAcceptReservation() << endl;

    unique_ptr<Reservation> eventReservation3 =
        make_unique<Reservation>(203, &visitorEvent3, &event1);

    cout << "[ParkEvent] Rebutja una tercera reserva?: "
         << !visitorEvent3.addReservation(std::move(eventReservation3)) << endl;

    visitorEvent1.getReservations().at(0)->cancel();

    cout << "[ParkEvent] Reserves actives després de cancel·lar (esperat 1): "
         << event1.getActiveReservationCount() << endl;

    cout << "[ParkEvent] Torna a acceptar reserves?: "
         << event1.canAcceptReservation() << endl;

    unique_ptr<Reservation> eventReservation4 =
        make_unique<Reservation>(204, &visitorEvent3, &event1);

    cout << "[ParkEvent] Accepta una reserva després de cancel·lar?: "
         << visitorEvent3.addReservation(std::move(eventReservation4)) << endl;

    cout << "[ParkEvent] Reserves actives finals (esperat 2): "
         << event1.getActiveReservationCount() << endl;

    // =========================================================
    // 11. TEST DEL RECOMPTE GLOBAL DEL PARK
    // =========================================================

    cout << endl;
    cout << "===== TEST GLOBAL RESERVATIONS PARK =====" << endl;

    cout << "[Park] Nombre d'elements reservables (esperat 8): "
         << park1.getReservableElements().size() << endl;

    cout << "[Park] Total de reserves actives (esperat 4): "
         << park1.getTotalActiveReservations() << endl;

    return 0;
}
