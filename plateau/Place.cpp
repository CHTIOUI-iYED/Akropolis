#include "Place.h"
#include <iostream>
void Place::afficher_construction() const {
    if (couleur == "bleu") {
        std::cout << "PB";
    }
    else if (couleur == "vert") {
        std::cout << "PV";
    }
    else if (couleur == "jaune") {
        std::cout << "PJ";
    }
    else if (couleur == "rouge") {
        std::cout << "PR";
    }
    else if (couleur == "violet") {
        std::cout << "PP";
    }
}