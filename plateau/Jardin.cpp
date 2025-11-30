#include "Jardin.h"
#include <vector>

//Jardin::Jardin(int id, bool v) : Quartier(id, v) {}

//Jardin::Jardin(const Jardin& q) : Quartier(q) {}

/*Jardin& Jardin::operator=(const Jardin& q) {
    if (this != &q) {
        Quartier::operator=(q);
    }
    return *this;
}*/

bool Jardin::est_valide(const std::vector<Construction*>& voisins)const {
    return true;
}
std::string Jardin::get_type_construction() const {
    return "Jardin";
}
