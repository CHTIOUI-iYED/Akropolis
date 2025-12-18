#include "Partie.h"
#include <iostream>
#include <limits>

Partie* Partie::instance = nullptr;

Partie& Partie::get_instance(int j, bool c, const bool var[5], const std::vector<std::string>& noms) {
    if (instance == nullptr) instance = new Partie(j, c, var, noms);
    return *instance;
}

Partie& Partie::get_instance(bool c, const bool var[5], const std::string& nom, const std::string& lvl) {
    if (instance == nullptr) instance = new Partie(c, var, nom, lvl);
    return *instance;
}


Partie& Partie::get_instance() { return *instance; }


//enlever le nombre de joueurs ca ne sert a rien, c'est un size du vecteur joueurs
Partie::Partie(int j, bool c, const bool var[5], const std::vector<std::string>& noms): nb_joueurs(j), courante(c){
    for (int i = 0; i < 5; ++i) variantes[i] = var[i];
    chantier = new Chantier(nb_joueurs);
    int taille_noms = noms.size();
    for (int i = 0; i < nb_joueurs; ++i) {
        std::string nom = (i < taille_noms) ? noms[i] : "Joueur " + std::to_string(i + 1);
        Joueur* nouveau = new Joueur(8, 8, 0, nom); // ATTENTION, devrait etre passé par partie?
        nouveau->set_nb_pierres(i + 1);
        joueurs.push_back(nouveau);
    }
   
}

Partie::Partie(bool c, const bool var[5], const std::string& nom, const std::string & lvl): nb_joueurs(2), courante(c) {
    
    for (int i = 0; i < 5; ++i) variantes[i] = var[i];
    chantier = new Chantier(nb_joueurs);    
    Joueur* nouveau = new Joueur(8, 8, 0, nom); // ATTENTION, devrait etre passé par partie?
    nouveau->set_nb_pierres(1);
	IllustreConstructeur* ia = new IllustreConstructeur(8, 8, 0, "IA", lvl);
    joueurs.push_back(nouveau);
    joueurs.push_back(ia);
}
Partie::~Partie() {
    for (auto j : joueurs) delete j;
    delete chantier;
    instance = nullptr;
}

bool Partie::setCourante() { courante = true; return courante; }
int Partie::getNbJoueurs() const { return nb_joueurs; }
std::vector<Joueur*> Partie::determiner_classement() {
    for (auto j : joueurs) j->get_score().maj_score(j->get_cite(), this->get_variantes());
    std::vector<Joueur*> cl = joueurs;
    std::sort(cl.begin(), cl.end(), [](Joueur* a, Joueur* b) { return a->get_score().get_valeur_score() > b->get_score().get_valeur_score(); });
    return cl;
}


void Partie::jouer() {

        // Boucle principale
        while (courante && !chantier->est_vide()) {
            for (Joueur* j : joueurs) {
                if (!courante) break;

                std::cout << "\n-----------------------------------\n";
                std::cout << "TOUR DE : " << j->getNom() << " (Pierres: " << j->get_nb_pierres() << ")\n";
                std::cout << "-----------------------------------\n";

                j->get_score().afficher_score();
                j->get_cite()->afficher_cite();
                //chantier->afficher_chantier();

                try {
                    j->jouer_tour(*chantier, variantes);  // variantes passe à Joueur
                }
                catch (const JoueurException& e) {
                    std::cout << e.what() << std::endl;
                    courante = false; // save ou quit
                }
                j->get_score().afficher_score();
                j->get_cite()->afficher_cite();
                std::cout << "-----------------------------------\n";
            }
        }

        std::cout << "=== PARTIE TERMINEE ===\n";
        determiner_classement(); // calcul du classement final
    }


