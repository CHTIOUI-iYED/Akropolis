#include "IllustreConstructeur.h"
#include "IA.h"

IllustreConstructeur::IllustreConstructeur(int longueur, int largeur, int pierres, const std::string& nom, const std::string& niveau)
    : Joueur(longueur, largeur, pierres, nom) {
    if (niveau == "facile") {
        this->niveau = new IAFacile();
    }
    else if (niveau == "moyen") {
        this->niveau = new IAMoyen();
    }
    else if (niveau == "difficile") {
        this->niveau = new IADifficile();
    }
    else {
        throw JoueurException("Niveau d'IA inconnu.");
    }
}
