# Lab 4: Classes Abstractes, Polimorfisme i Gestió de Reserves
**Grup:** G201-04  
**Alumnes:** Margalida Ferriol Torres, Martí Carrasco Guitart

---

## 1. Introducció

L'objectiu d'aquesta sessió de laboratori és ampliar el sistema de gestió d'un parc d'atraccions desenvolupat al Lab 3, traduint a C++ el diagrama de classes UML dissenyat durant el Seminari 3. Mantenint tota la funcionalitat existent relativa al parc, les àrees, els visitants, els tiquets i les atraccions especialitzades, aquesta ampliació introdueix tres millores arquitectòniques principals:

1. **Preparació Polimòrfica de les Atraccions:** Transformació de la classe `Attraction` en una classe base abstracta amb el mètode virtual pur `prepare()`, de manera que cada tipus d'atracció (`RollerCoaster`, `WaterRide` i `Simulator`) executi les seves pròpies comprovacions de seguretat i sistemes abans de posar-se en marxa.
2. **Sistema de Gestió de Reserves:** Introducció de la classe `Reservation` i integració de la gestió de reserves tant a `Visitor` com a `Attraction`. El sistema controla els límits de capacitat, evita reserves o identificadors duplicats i conserva l'historial de reserves cancel·lades.
3. **Consistència Bidireccional Visitant–Àrea i Propietat de Memòria:** Substitució de la ubicació basada en cadenes de text (`string`) a `Visitor` per punters a objectes (`Area*`), garantint la consistència mútua entre `Visitor` i `Area` i establint regles clares de propietat d'objectes en C++ mitjançant punters intel·ligents (`std::unique_ptr`) i punters observadors (*non-owning pointers*).

---

## 2. Diagrama de Classes UML Final

> *[Inseriu aquí la imatge exportada del vostre diagrama de classes UML final del Seminari 3 / Lab 4, per exemple: `![Diagrama de Classes UML](uml_lab4.png)`]*

---

## 3. Implementació

El disseny UML del Seminari 3 s'ha traslladat a fitxers modulars de capçalera (`.h`) i d'implementació (`.cpp`) dins del directori `Lab4`.

### 3.1 Classe Abstracta `Attraction` i Subclasses Especialitzades
* **`Attraction` (`Attraction.h`, `attraction.cpp`):**
  * S'ha convertit en abstracta declarant `virtual void prepare() = 0;` i afegint un destructor virtual `virtual ~Attraction() = default;` per garantir l'alliberament correcte de les instàncies derivades a través de punters de la classe base.
  * S'ha afegit l'atribut `bool prepared` (inicialitzat a `false`), consultable mitjançant `isPrepared() const` i actualitzat per les subclasses a través del mètode protegit `setPrepare(bool)`.
  * S'han adaptat els mètodes del cicle de vida operatiu: `start()` només posa `running = true` si `isPrepared()` és `true`; `stop()` reinicia tant `running` com `prepared` a `false`, obligant a repetir el procés de preparació abans de tornar a engegar l'atracció.
  * S'han implementat els mètodes de gestió de reserves: `canAcceptReservation()`, `addReservation()`, `removeReservation()`, `getReservations()`, `getActiveReservationCount()`, `getReservationCount()` i `getCancelledReservationCount()`.
* **Atraccions Especialitzades (`RollerCoaster`, `WaterRide`, `Simulator`):**
  * Cada subclasse sobreescriu `prepare()`. El mètode comprova primer que l'atracció no estigui en marxa (`!isRunning()`), executa la revisió específica de la subclasse (`checkSafetySystem()` a `RollerCoaster`, `prepareWaterPump()` a `WaterRide` i `resetSimulation()` a `Simulator`) i actualitza l'estat amb `setPrepare(true)`.

### 3.2 La Classe `Reservation`
* **`Reservation` (`Reservation.h`, `reservation.cpp`):**
  * Emmagatzema un identificador enter `id`, un estat booleà `status` (inicialitzat a `true` per indicar que està activa) i punters no propietaris `Visitor* visitor` i `Attraction* attraction`.
  * Proporciona els mètodes `getId()`, `getStatus()`, `isActive()`, `getVisitor()` i `getAttraction()`.
  * Implementa `cancel()`, que canvia `status` a `false` de manera permanent sense esborrar l'objecte, garantint que les reserves cancel·lades romanguin a l'historial tant del visitant com de l'atracció mentre alliberen plaça.

### 3.3 Ampliacions a `Visitor`, `Area` i `Park`
* **`Visitor` (`Visitor.h`, `visitor.cpp`):**
  * S'ha substituït l'atribut de text de l'àrea per `Area* currentArea` (inicialitzat a `nullptr`).
  * S'ha modificat `moveToArea(Area* area)` per mantenir la consistència bidireccional: si el visitant ja es troba en una àrea, s'elimina de l'àrea anterior (`currentArea->removeVisitor(this)`), s'actualitza `currentArea` i s'afegeix a l'àrea de destí (`area->addVisitor(this)`).
  * Gestiona un `std::vector<std::unique_ptr<Reservation>>` que atorga al visitant la propietat exclusiva de les seves reserves, juntament amb `addReservation()`, `getReservations()`, `getActiveReservationsCount()` i `hasActiveReservation()`.
  * Al destructor `~Visitor()`, s'elimina el visitant de `currentArea` i es desvinculen les seves associacions de les atraccions corresponents abans que els objectes `unique_ptr<Reservation>` siguin destruïts.
* **`Area` (`Area.h`, `area.cpp`):**
  * Emmagatzema una col·lecció de punters no propietaris `Visitor*` i implementa `getVisitorCount()`, `containsVisitor()`, `addVisitor()`, `removeVisitor()` i `getVisitors()`, identificant els visitants per la seva adreça de memòria per evitar col·lisions de noms i duplicats.
  * Emmagatzema les atraccions de manera polimòrfica i impedeix eliminar una atracció mentre tingui reserves associades.
* **`Park` (`Park.h`, `park.cpp`):**
  * Conserva la gestió de col·leccions de punters no propietaris `Area*` i `Visitor*`, evitant registres duplicats i prohibint l'eliminació d'una àrea mentre contingui visitants.

---

## 4. Solucions Alternatives i Decisions de Disseny

### 4.1 Principis de Programació Orientada a Objectes
* **Abstracció i Polimorfisme:** Declarar `prepare()` com a funció virtual pura a `Attraction` permet recórrer un contenidor heterogeni `std::vector<Attraction*>` i invocar `attr->prepare()` de manera uniforme. En temps d'execució, l'enllaç dinàmic (*dynamic dispatch*) resol la crida cap a la implementació concreta de cada subclasse sense necessitat de comprovar tipus (`dynamic_cast`).
* **Encapsulació:** L'atribut `prepared` es manté `private` dins d'`Attraction` amb un mètode modificador `protected` (`setPrepare(bool)`). D'aquesta manera s'evita que codi extern (com el `main()`) pugui marcar una atracció com a preparada sense executar prèviament la rutina de preparació de la subclasse.

### 4.2 Propietat d'Objectes vs. Associacions en C++
Atès que C++ no permet emmagatzemar referències directament dins d'un `std::vector` i exigeix gestionar explícitament el cicle de vida dels objectes, s'ha separat la **propietat** de les **associacions**:
* **Propietat (`std::unique_ptr`):** `Visitor` és el propietari exclusiu dels seus objectes `Reservation` (`std::vector<std::unique_ptr<Reservation>>`), i `Area` gestiona les seves atraccions. L'ús de `std::unique_ptr` garanteix l'alliberament automàtic de memòria i evita fuites (*memory leaks*).
* **Associacions (Punters crus `T*`):** `Attraction` emmagatzema `std::vector<Reservation*>` (apuntant a la mateixa instància `Reservation` que posseeix `Visitor` sense duplicar dades), `Area` emmagatzema `std::vector<Visitor*>`, i `Reservation` manté punters `Visitor*` i `Attraction*`.
* **Alternativa considerada:** Es va valorar l'ús de `std::shared_ptr` i `std::weak_ptr` entre `Visitor` i `Attraction` per evitar desvincular manualment els punters a `~Visitor()`. Finalment es va optar per `std::unique_ptr` combinat amb punters observadors perquè la propietat és estrictament jeràrquica (cada reserva pertany a un únic visitant), evitant la sobrecàrrega del comptador de referències i possibles dependències cícliques.

### 4.3 Historial de Reserves vs. Esborrat
* En lloc d'eliminar elements del vector amb `vector::erase()` quan es cancel·la una reserva, `cancel()` canvia l'atribut `status` a `false`. Així, `getActiveReservationCount()` comptabilitza únicament les reserves actives (`isActive() == true`), mentre que `getReservations().size()` conserva l'historial complet de l'atracció.

---

## 5. Proves i Validació

El programa principal (`main()`) s'ha ampliat per verificar tant la retrocompatibilitat amb el Lab 3 com totes les noves funcionalitats del Lab 4:

1. **Preparació Polimòrfica i Estats Operatius:**
   * S'han emmagatzemat punters de `RollerCoaster`, `WaterRide` i `Simulator` en un `std::vector<Attraction*>`.
   * S'ha comprovat que cridar `start()` abans de `prepare()` no engega l'atracció (`isRunning() == false`), que cridar `prepare()` seguit de `start()` la posa en marxa (`isRunning() == true`) i que `stop()` reinicia `isPrepared()` a `false`.
2. **Capacitat de Reserves, Duplicats i Cancel·lacions:**
   * S'ha creat una atracció amb `maxCapacity = 2` i s'hi han registrat dues reserves actives (`getActiveReservationCount() == 2`, `canAcceptReservation() == false`).
   * S'ha intentat afegir una tercera reserva amb l'atracció plena, verificant que és rebutjada i que la mida de l'historial es manté en `2`.
   * S'ha cancel·lat la primera reserva (`r1.cancel()`), comprovant que les reserves actives baixen a `1`, `canAcceptReservation()` torna a ser `true` i l'historial conserva `2` registres.
   * S'ha registrat finalment la tercera reserva, obtenint `2` reserves actives i `3` registres totals a l'historial.
3. **Consistència Bidireccional Visitant–Àrea:**
   * S'ha verificat que un `Visitor` acabat de crear té `getCurrentArea() == nullptr`.
   * S'ha mogut el visitant entre `Mediterranea` i `Far West`, confirmant que `visitor.getCurrentArea()` s'actualitza correctament, `Far West` incorpora el visitant i `Mediterranea` l'elimina automàticament.
4. **Compatibilitat amb el Lab 3:**
   * S'ha validat que la creació i invalidació de tiquets, el càlcul de despesa (`getTotalSpent()`), el recompte de tiquets vàlids (`getValidTicketsCount()`) i les operacions específiques de cada atracció (`isExtremeCoaster()`, `isVisitorAllowed()`, `isHighIntensity()`) continuen funcionant correctament.

---

## 6. Conclusions

L'ampliació del sistema integra de manera satisfactòria les classes abstractes, el polimorfisme en temps d'execució i la gestió coordinada de reserves mantenint una clara separació de responsabilitats. La distinció entre punters intel·ligents propietaris (`std::unique_ptr`) i punters observadors ha permès una gestió determinista de la memòria sense duplicar informació entre `Visitor` i `Attraction`.

Les principals dificultats trobades durant el desenvolupament han estat coordinar les actualitzacions bidireccionals d'estat (garantint que `Visitor` i `Area` no tinguin mai dades contradictòries, i que les reserves cancel·lades alliberin capacitat sense desaparèixer de l'historial) així com controlar l'ordre de destrucció dels objectes perquè les associacions no propietàries es desvinculin de forma segura. En conjunt, la solució implementada reflecteix fidelment el model UML del Seminari 3 i supera tots els casos de prova sense errors.