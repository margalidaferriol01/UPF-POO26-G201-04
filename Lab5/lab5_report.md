# Lab 4 Report

## 1. Introducció

L’objectiu d’aquest projecte és desenvolupar un sistema de gestió d’un parc d’atraccions que permeti administrar àrees, visitants, atraccions, tiquets i reserves. En aquesta pràctica, el s'amplia el sistema perquè les reserves també es puguin fer per a esdeveniments organitzats pel parc, com ara espectacles o visites guiades.

Les atraccions concretes (`RollerCoaster`, `WaterRide` i `Simulator`) hereten de la classe abstracta `Attraction`. `Reservable` (interfície) conté totes les operacions de reserva, i s'implementa a `ParkEvent` per a les activitats del parc. `Reservation`, `Visitor` i `Park` també s’han adaptat per treballar amb la interfície. Hem utilitzat el diagrama UML proporcionat al Lab.
<img width="1016" height="517" alt="Screenshot 2026-12-07 at 19 02 43" src="https://github.com/user-attachments/assets/10d808e8-a04b-49d0-92da-3581d366a1c7" />


## 2. Implementació

### 2.1. Interfície `Reservable`

`Reservable` és una interfície abstracta amb un destructor virtual. Defineix operacions per consultar la capacitat màxima, comprovar si es poden acceptar reserves, registrar-les, obtenir-ne l’historial, comptar les reserves actives i eliminar una reserva.

Tant `Attraction` com `ParkEvent` implementen aquesta interfície. Això fa que el sistema de reserves pugui tenir punters a `Reservable`.

### 2.2. Atraccions i àrees

`Attraction` conserva les dades i funcionalitats: nom, capacitat, durada, preu, estat de funcionament i preparació, visitants i historial de reserves. Continua sent abstracta perquè les subclasses implementen `prepare()`.

`RollerCoaster`, `WaterRide` i `Simulator` especialitzen el comportament de les atraccions. Així es manté el polimorfisme desenvolupat anteriorment, mentre que les operacions de reserva s'implementen també a través de `Reservable`.

`Area` conté les atraccions i una col·lecció de visitants no propietària. Les atraccions s’hi emmagatzemen amb `unique_ptr`; en canvi, els visitants s’hi representen amb punters no propietaris. La classe permet afegir i eliminar atraccions, consultar-ne la llista i gestionar els visitants presents.

### 2.3. Esdeveniments del parc

`ParkEvent` representa esdeveniments amb nom, data, hora d’inici, durada, capacitat màxima i preu. També té punters a les reserves associades i les operacions de `Reservable`.

El recompte de capacitat té en compte només les reserves actives. El mètode `addReservation()` comprova que la reserva no sigui nul·la, que estigui activa, que faci referència al mateix esdeveniment, que hi hagi capacitat i que no s’hagi registrat ja el mateix objecte. `getReservations()` permet consultar l’historial, i `removeReservation()` retira una reserva de la col·lecció.

### 2.4. Reserves i visitants

`Reservation` conté un identificador, l’estat, i punters no propietaris al visitant i a l’element reservable. La classe manté un conjunt estàtic d’identificadors utilitzats i assigna un identificador alternatiu quan el rebut és invàlid o ja existeix. Les reserves es creen actives i `cancel()` n’actualitza l’estat.

`Visitor` és propietari de les seves reserves mitjançant `unique_ptr`. En afegir-ne una, comprova que pertanyi al visitant, que tingui un element reservable associat, que sigui activa, que no hi hagi ja una reserva activa per al mateix element i que l’identificador no estigui duplicat a la col·lecció del visitant. Després registra el mateix objecte al reservable; només si aquesta operació té èxit, el visitant n’assumeix la propietat.

### 2.5. Gestió del parc

`Park` conté punters no propietaris a les àrees, als visitants i als esdeveniments registrats. Inclou operacions per registrar, eliminar, consultar i cercar esdeveniments. Eliminar un esdeveniment de `Park` només el treu de la col·lecció de registre; no destrueix l’objecte.

`getReservableElements()` retorna un vector de punters a `Reservable` amb les atraccions de les àrees registrades i els esdeveniments registrats. `getTotalActiveReservations()` suma les reserves actives de tots aquests elements mitjançant la interfície.

## 3. Decisions de disseny

S’utilitzen `unique_ptr` quan una classe és responsable de la destrucció d’un objecte, i punters normals per representar associacions no propietàries. Aquest enfocament redueix el risc de destruccions duplicades.

## 4. Proves

El programa de prova de `testPark.cpp` conté comprovacions de funcionalitats desenvolupades en laboratoris anteriors i del sistema de reserves d’atraccions. Inclou:

- Moviments de visitants entre àrees i prevenció d’associacions duplicades.
- Rebuig d’eliminar una àrea que encara té visitants.
- Comprovacions de l’estat de les atraccions abans i després de preparar-les, incloent-hi l’ús polimòrfic de `prepare()`.
- Creació de reserves, detecció d’una segona reserva activa per la mateixa atracció i assignació d’identificadors no duplicats.
- Rebuig d’una reserva sense visitant i de reserves que superarien la capacitat.
- Cancel·lació d’una reserva, comprovació de que marxa del recompte d’actives i que l’historial es conserva.

## 5. Conclusió

La solució implementa una interfície comuna per a les reserves, generalitza `Reservation` i adapta `Visitor` i `Park` per poder treballar amb atraccions i esdeveniments. També manté la distinció entre propietat i associació no propietària.
