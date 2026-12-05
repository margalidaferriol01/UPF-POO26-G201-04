#ifndef AREA_H
#define AREA_H

#include <string>
#include <vector>
#include <memory>
#include "Attraction.h"
using namespace std;

class Visitor; // afegim la classe Visitor per així no haver d'incloure el .h corresponent
class Area {
private:
    string name;
    string description;
    vector<unique_ptr<Attraction>> attractions;
    vector<Visitor*> visitors;

public:
    Area(string name, string description);

    //getters i setters
    string getName() const;
    string getDescription() const;
    void setDescription(string d);

    //mètodes de gestió d'atraccions
    bool addAttraction(unique_ptr<Attraction> attraction);
    bool removeAttraction(string name);

    //mètodes de gestió de visitants
    void addVisitor(Visitor* visitor);
    bool removeVisitor(Visitor* visitor);
    const vector<Visitor*>& getVisitors() const;
    int getVisitorCount() const;
    bool containsVisitor(Visitor* visitor) const;

    //extensió 6.2 lab 3
    int getRunningAttractionsCount();
    bool hasAttraction(string name);
    int getTotalAreaAttractionsCount();

    //extensió lab5
    vector<Attraction*> getAttractions() const;
};

#endif