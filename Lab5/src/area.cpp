#include "Area.h"
#include "Visitor.h"

Area::Area(string name, string description) {
    this->name = name;
    this->description = description;
}

string Area::getName() const {
    return this->name;
}

string Area::getDescription() const {
    return this->description;
}

void Area::setDescription(string d) {
    this->description = d;
}

bool Area::addAttraction(unique_ptr<Attraction> attraction) {
    if (attraction == nullptr) {
        return false;
    }

    for (const auto& existing : attractions) {
        if (existing->getName() == attraction->getName()) {
            return false;
        }
    }

    attractions.push_back(std::move(attraction));
    return true;
}

bool Area::removeAttraction(string name) {
    for (auto it = attractions.begin(); it != attractions.end(); ++it) {
        if ((*it)->getName() == name && (*it)->getReservationCount() == 0) {
            attractions.erase(it);
            return true;
        }
    }

    return false;
}

int Area::getRunningAttractionsCount(){
    int count = 0;
    // size_t és un enter sense signe
    for (const auto& attraction : attractions) {
        if (attraction->isRunning()) {
            count++;
        }
    }
    return count;
}

bool Area::hasAttraction(string name){
    for (const auto& attraction : attractions) {
        if (attraction->getName() == name) {
            return true;
        }
    }
    return false; // si no se-n'ha trobat cap que coincideixi
}

int Area::getTotalAreaAttractionsCount(){
    return attractions.size();
}

void Area::addVisitor(Visitor* visitor)
{
    if (visitor == nullptr) {
        return;
    }

    for (Visitor* existing : visitors) {
        if (existing == visitor) {
            return;
        }
    }

    visitors.push_back(visitor);
}

bool Area::removeVisitor(Visitor* visitor)
{
    for (auto it = visitors.begin(); it != visitors.end(); ++it) {
        if (*it == visitor) {
            visitors.erase(it);
            return true;
        }
    }

    return false;
}

const vector<Visitor*>& Area::getVisitors() const
{
    return visitors;
}

int Area::getVisitorCount() const
{
    return visitors.size();
}

bool Area::containsVisitor(Visitor* visitor) const
{
    for (Visitor* existing : visitors) {
        if (existing == visitor) {
            return true;
        }
    }

    return false;
}

vector<Attraction*> Area::getAttractions() const
{
    vector<Attraction*> result;

    for (const auto& attraction : attractions) {
        if (attraction != nullptr) {
            result.push_back(attraction.get());
        }
    }

    return result;
}