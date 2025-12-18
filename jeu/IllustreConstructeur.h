#pragma once
#include "Joueur.h"
#include "IA.h"

class IllustreConstructeur : public Joueur {
    IaDiff* niveau;
public:
    IllustreConstructeur(int longueur, int largeur, int pierres, const std::string& nom, const std::string& niveau);
    void jouer_tour(Chantier& c, const bool variantes[5]) { niveau->jouer_tour(*this, c, variantes); }
    ~IllustreConstructeur() { delete niveau; }
};
