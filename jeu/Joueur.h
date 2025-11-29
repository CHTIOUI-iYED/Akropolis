#pragma once
#include "../plateau/Cite.h"
#include "../plateau/Chantier.h"
#include "../exceptions/JoueurException.h"
#include <string>
#include <iostream>
#include<memory>
class Joueur {
private:
    std::unique_ptr<Cite> cite;
    int score;
    int nb_pierres;
    std::string nom;
public:
    Joueur(int longueur, int largeur, int pierres, const std::string& nom) : cite(std::make_unique<Cite>(longueur, largeur)), score(0), nb_pierres(pierres), nom(nom) {}
    void maj_score();
    void debiter_pierres(int nb) { score = score - nb; }
    void set_score(int s) { score = s; }
    int get_score() { return score; }
    void placer_tuiles_temporairement(Coordonnee& c1, Coordonnee& c2, Coordonnee& c3, Tuile* t);
    void confirmer_emplacement(Chantier& chantier);
    void choisir_tuile(int rang, Chantier& chantier);// pas besoin de la mettre dans joueur (?)
    const std::string& getNom() { return nom; }
    Cite* get_cite() { return cite.get(); }

    //void ajouter_tuile();
    void set_nb_pierres(int nb) { nb_pierres = nb; }
    int get_nb_pierres() { return nb_pierres; }
   //void tourner_tuile_temporaire();
};
