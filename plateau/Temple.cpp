#include "Temple.h"
#include <vector>
#include <iostream>

//Temple::Temple(int id, bool v) : Quartier(id, v) {}

//Temple::Temple(const Temple& q) : Quartier(q) {}

/*Temple& Temple::operator=(const Temple& q) {
    if (this != &q) {
        Quartier::operator=(q);
    }
    return *this;
}*/

bool Temple::est_valide(const std::vector<Construction*>& voisins) const{
    if (voisins.size() < 6) {
        return false;
    }
    return true; 
}
bool Temple::variante_hauteur(int etage) {
    return (etage >= 1);
}
std::string Temple::get_type_construction() const {
    return "Temple";
}

void Temple::afficher_construction() const {
    std::cout << "T ";
    return;
}