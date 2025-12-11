#include "Partie.h"
#include <iostream>
#include <limits>

Partie* Partie::instance = nullptr;

Partie& Partie::get_instance(int j, bool c, const bool var[5], const std::vector<std::string>& noms) {
    if (instance == nullptr) instance = new Partie(j, c, var, noms);
    return *instance;
}

Partie& Partie::get_instance() { return *instance; }

Partie::Partie(int j, bool c, const bool var[5], const std::vector<std::string>& noms): nb_joueurs(j), courante(c){
    for (int i = 0; i < 6; ++i) variantes[i] = var[i];
    chantier = new Chantier(nb_joueurs);
    std::cout << "creation chantier";
    int taille_noms = noms.size();
    for (int i = 0; i < nb_joueurs; ++i) {
        std::string nom = (i < taille_noms) ? noms[i] : "Joueur " + std::to_string(i + 1);
        Joueur* nouveau = new Joueur(5, 5, 0, nom); // ATTENTION, devrait etre passé par partie?
        nouveau->set_nb_pierres(i + 1);
        joueurs.push_back(nouveau);
    }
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
    std::string input;
    //Afin de prendre en compte la tuile de départ dans le score initial des joueurs :
    for (Joueur* j : joueurs) {
        j->get_score().maj_score(j->get_cite(), this->get_variantes());
    }
    // Boucle principale de la partie :
    while (courante && !chantier->est_vide()) {
        for (Joueur* j : joueurs) {
            if (!courante) break;
            Cite* cite = j->get_cite();
            std::cout << "\n-----------------------------------" << std::endl;
            std::cout << "TOUR DE : " << j->getNom() << " (Pierres: " << j->get_nb_pierres() << ")" << std::endl;
            std::cout << "-----------------------------------" << std::endl;
            j->get_score().afficher_score();
            std::cout << "-----------------------------------" << std::endl;
            cite->afficher_cite();
            std::cout << "\nChantier actuel :" << std::endl;
            chantier->afficher_chantier();
            bool tour_termine = false;
            while (!tour_termine) {
                int index_tuile = -1;
                std::cout << "> Choisir tuile (0-" << chantier->get_taille() - 1 << ") ou 'save'/'quit' : ";
                std::cin >> input;
                if (input == "quit") { courante = false; break; }
                if (input == "save") { std::cout << "Sauvegarde..." << std::endl; courante = false; break; }
                try {
                    index_tuile = std::stoi(input);
                }
                catch (...) {
                    std::cout << "Entree invalide." << std::endl;
                    continue;
                }
                try {
                    j->choisir_tuile(index_tuile, *chantier);
                }
                catch (const JoueurException& e) {
                    std::cout << "Erreur: " << e.what() << std::endl;
                    // re-demander le choix de tuile
                    continue;
                }
                bool placement_confirme = false;
                cite->afficher_cite();

                while (!placement_confirme) {
    
                    // On déclare les variables pour les coordonnées
                    std::vector<Coordonnee> coordonnes;
                    bool saisie_valide_et_placee = false;
 
                    // Cette boucle tourne tant que les coordonnées ne sont pas valides 
                    // (soit syntaxiquement, soit logiquement selon les règles du jeu)
                    while (!saisie_valide_et_placee) {
                        coordonnes.clear(); // On vide le vecteur à chaque tentative
 
                        // 1. On récupère les 3 coordonnées
                        for (size_t i = 0; i < 3; i++) {
                            int x, y;
                            std::cout << "> Coordonnees (X Y) : ";
                            std::cin >> x >> y;
                            coordonnes.push_back(Coordonnee(x, y));
                        }
 
                        // 2. On essaie de placer temporairement
                        try {
                            j->placer_tuiles_temporairement(
                                coordonnes[0], coordonnes[1], coordonnes[2],
                                cite->get_tuile_temporaire()
                            );
 
                            saisie_valide_et_placee = true; 
                        }
                        catch (const JoueurException& e) {
                            std::cout << "/!\\ Erreur de placement : " << e.what() << std::endl;
                            std::cout << "Veuillez recommencer la saisie des coordonnees.\n" << std::endl;
                        }
                    }
 
                    bool choix_action_termine = false;
 
                    while (!choix_action_termine) {
        
                        cite->afficher_cite();
 
                        std::cout << "> Action ? (tourner / changer_coord / changer_tuile / confirmer) : ";
                        std::cin >> input;
 
                        if (input == "tourner") {
                            cite->get_tuile_temporaire()->rotation_tuile(1);
                            j->placer_tuiles_temporairement(
                                coordonnes[0], coordonnes[1], coordonnes[2],
                                cite->get_tuile_temporaire()
                            );
                            std::cout << "Rotation effectuee." << std::endl;
                        }
                        else if (input == "changer_coord") {
                            std::cout << "Retour au choix des coordonnees..." << std::endl;
                            cite->afficher_cite();
                            choix_action_termine = true;    
                        }
                        else if (input == "changer_tuile") {
                            j->changer_tuile();
                            std::cout << "Changement de tuile :" << std::endl;
                            chantier->afficher_chantier();
                            std::cout << "Indice tuile (0-" << chantier->get_taille() - 1 << ") : ";
                            std::string idxs;
                            std::cin >> idxs;
                            try {
                                int new_idx = std::stoi(idxs);
                                try {
                                    j->choisir_tuile(new_idx, *chantier);
                                }
                                catch (const JoueurException& e) {
                                    std::cout << "Erreur: " << e.what() << std::endl;
                                }
                            }
                            catch (...) {
                                std::cout << "Entree invalide." << std::endl;
                            }
                        }
                        else if (input == "confirmer") {
                            j->confirmer_emplacement(*chantier);
                            j->get_score().maj_score(j->get_cite(), this->get_variantes());
                            std::cout << "Coup valide !" << std::endl;
                            
                            std::cout << "-----------------------------------" << std::endl;
                            j->get_score().afficher_score();
                            std::cout << "-----------------------------------" << std::endl;

                            placement_confirme = true;     
                            choix_action_termine = true;
                            tour_termine = true;
                        }
                    }
                }
            }
        }
    }
    std::cout << "=== PARTIE TERMINEE ===" << std::endl;
    determiner_classement();

}
