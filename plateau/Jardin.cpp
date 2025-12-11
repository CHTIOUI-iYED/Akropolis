#include "Jardin.h"
#include <vector>
#include <iostream>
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

//d'abord regarder si le jardin à un voisiin vide, puis regarder si tout les voisins de cet eventuel voisin vide ne sont eux pas vide.
bool Jardin::est_valide_variante(const std::vector<Construction*>& voisins, const int etage) const{
    /*
    for (Construction* voisin : voisins) {
        if (voisin == nullptr) {
            for (Construction* voisin_de_voisin : voisins) {
                bool lac_trouve = true;
                if (voisin_de_voisin == nullptr) {
                    lac_trouve = false;
                    break;
                }

                return lac_trouve;
            }
        }
    }*/
    return false;
}

void Jardin::afficher_construction() const {
    std::cout << "J ";
    return;
}
