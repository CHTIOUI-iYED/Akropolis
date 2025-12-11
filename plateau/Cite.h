#pragma once
#include "Hexagone.h"
#include "Tuile.h"
#include "Coordonnee.h"
#include <map>
#include <memory>

class Cite {
private:
    std::map<Coordonnee, std::unique_ptr<Hexagone>> carte;
    Tuile* tuile_temporaire;
    Tuile initiale;

    //int prochain_id_chaine;
    std::vector<Coordonnee> position_temporaire; 
    //pour le constructeur: faire une initialisation puis dans le corps faire une methode initialiser_tuile qui cr�e toutes les constructions
    //il faudra g�rer le fait de s�parer une chaine d'habitation (ou pas)
 
public:
    Cite(int longueur, int largeur);
    void afficher_cite() const;
    Hexagone& recherche_hexagone(const Coordonnee& c) const;
    void maj_cite();
    void set_tuile_temporaire(Tuile* t);
    Tuile* get_tuile_temporaire() const { return tuile_temporaire; }

    const std::vector<Coordonnee>& get_position_temporaire() const { return position_temporaire; }
    void set_position_temporaire(std::vector<Coordonnee>& t);
    std::vector<Construction*> get_voisins(const Coordonnee& c) const;
    const std::map<Coordonnee, std::unique_ptr<Hexagone>>& get_carte() const { return carte; }
    bool contient(const Coordonnee& c) const {return carte.find(c) != carte.end();}
	~Cite() = default;

};
