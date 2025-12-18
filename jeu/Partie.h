#pragma once
#include <vector>
#include <string>
#include <iostream>
#include <algorithm>
#include "Joueur.h"
#include "../plateau/Chantier.h"
#include "../jeu/IllustreConstructeur.h"
class Partie {
private:
    static Partie* instance;
    const int nb_joueurs;
    bool courante;
    bool variantes[5]; //Ne pas supprimer ce commentaire : Habitation, Marche, Caserne, Temple, Jardin
    std::vector<Joueur*> joueurs;
    Chantier* chantier;
    Partie(int j, bool c, const bool var[5], const std::vector<std::string>& noms);
    Partie(bool c, const bool var[5], const std::string& nom, const std::string& lvl);

public:
    Partie(const Partie&) = delete;
    void operator=(const Partie&) = delete;
    ~Partie();
    static Partie& get_instance(int j, bool c, const bool var[5], const std::vector<std::string>& noms);
	static Partie& get_instance(bool c, const bool var[5], const std::string& nom, const std::string& lvl);
    static Partie& get_instance();
    bool setCourante();
    int getNbJoueurs() const;
    std::vector<Joueur*> determiner_classement();
    void jouer();
    const bool* get_variantes() const{ return variantes;}
    
    std::vector<Joueur*>& get_joueurs() { return joueurs; }
    Chantier* get_chantier() const { return chantier; }
};
