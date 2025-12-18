#pragma once
#include "Tuile.h"
#include <vector>
using TC = TypeConstruction;
using namespace std;

class Chantier {
private:
    int taille_max_chantier;               // taille max du chantier
    int taille_chantier;
    vector<Tuile*> tuile_usees;
    vector<Tuile*> pioche;    // tuiles disponibles dans le chantier
    int taille_de_pioche;// parler + ajouter au constructeur
    std::vector<TypeConstruction> element = {
        TC::K,TC::K,TC::PP,
        TC::K,TC::K,TC::PP,
        TC::K,TC::K,TC::J,
        TC::K,TC::K,TC::PV,
        TC::K,TC::K,TC::T,
        TC::K,TC::K,TC::C,
        TC::K,TC::K,TC::PR,
        TC::K,TC::K,TC::PR,
        TC::K,TC::K,TC::M,
        TC::K,TC::K,TC::PJ,
        TC::K,TC::K,TC::PJ,
        TC::K,TC::K,TC::H,
        TC::K,TC::K,TC::PB,
        TC::K,TC::K,TC::PB,
        TC::K,TC::K,TC::PB,
        TC::K,TC::H,TC::H,
        TC::K,TC::H,TC::H,
        TC::K,TC::H,TC::H,
        TC::K,TC::PJ,TC::T,
        TC::K,TC::H,TC::M,
        TC::K,TC::H,TC::M,
        TC::K,TC::M,TC::H,
        TC::K,TC::M,TC::H,
        TC::K,TC::PB,TC::M,
        TC::K,TC::PR,TC::H,
        TC::K,TC::H,TC::T,
        TC::K,TC::H,TC::PP,
        TC::K,TC::PP,TC::H,
        TC::K,TC::T,TC::H,
        TC::K,TC::H,TC::J,
        TC::K,TC::H,TC::PV,
        TC::K,TC::J,TC::PB,
        TC::K,TC::PV,TC::H,
        TC::K,TC::M,TC::T,
        TC::K,TC::T,TC::M,
        TC::K,TC::J,TC::M,
        TC::K,TC::C,TC::H,
        TC::K,TC::C,TC::H,
        TC::K,TC::H,TC::PR,
        TC::K,TC::H,TC::C,
        TC::K,TC::J,TC::C,
        TC::K,TC::C,TC::T,
        TC::K,TC::C,TC::M,
        TC::K,TC::M,TC::C,
        TC::K,TC::M,TC::C,
        TC::K,TC::C,TC::PJ,
        TC::H,TC::PV,TC::C,
        TC::H,TC::M,TC::PV,
        TC::H,TC::C,TC::M,
        TC::H,TC::PJ,TC::J,
        TC::H,TC::M,TC::J,
        TC::H,TC::M,TC::T,
        TC::H,TC::PP,TC::M,
        TC::PB,TC::C,TC::M,
        TC::H,TC::T,TC::PJ,
        TC::H,TC::PP,TC::C,
        TC::H,TC::C,TC::J,
        TC::H,TC::M,TC::PR,
        TC::H,TC::T,TC::C,
        TC::PB,TC::M,TC::T,
        TC::H,TC::PR,TC::T,
    };

public:
    explicit Chantier(int nb_joueurs); //constructeur
    int calculer_cout_piocher_tuile(int i) const;       // retourne le cot de la tuile i
    void afficher_chantier() const;       // affiche la rivire
    void maj_chantier(Tuile* tuile_a_supprimer);
    Tuile* get_tuile(int i) const { return pioche[i]; }
    int get_taille() const { return taille_chantier; }
    bool est_vide() const;
    const std::vector<Tuile*>& get_tuiles_disponibles() const { return pioche; }
    ~Chantier();

};
