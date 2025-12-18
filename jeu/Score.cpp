#include "Score.h"
#include <iostream>
#include <iomanip>
#include <string>
#include <algorithm>

// Renvoie -1 si la coordonée n'est pas dans le vecteur, sinon renvoi son index
int appartient(const std::vector<Coordonnee>& vec, Coordonnee element) {
    auto it = std::find(vec.begin(), vec.end(), element);
    if (it != vec.end()) {
        return std::distance(vec.begin(), it);
    }
    return -1;
}

void Score::maj_score(const Cite* cite, const bool variantes[5]) {

    this->reset_score();

    for (auto& tuple : cite->get_carte()) {

        const Coordonnee& coord = tuple.first;
        Hexagone& hex = cite->recherche_hexagone(coord);
        Construction* constr = hex.get_constru();
        int etage = hex.get_etage();

        // On regarde dans la tuile temporaire au cas ou y serait.
        int index_dans_tuile_temporaire = appartient(cite->get_position_temporaire(), coord);
        if (index_dans_tuile_temporaire != -1) {
            if (constr != nullptr) {
                etage++;
            }
            // Défense : vérifier que la tuile temporaire existe avant de la déréférencer
            Tuile* ttemp = cite->get_tuile_temporaire();
            if (ttemp) {
                constr = ttemp->get_constru(index_dans_tuile_temporaire);
            }

        }


        if (constr) {
            if (constr->get_type_construction() == "Place") {
                Place* place = dynamic_cast<Place*>(constr);
                std::string couleur = place->getCouleur();

                if (couleur == "jaune") // Modification 02/12
                    incrementer_etoiles_places(1, place->getNbEtoiles());
                else if (couleur == "violet")
                    incrementer_etoiles_places(3, place->getNbEtoiles());
                else if (couleur == "rouge")
                    incrementer_etoiles_places(2, place->getNbEtoiles());
                else if (couleur == "vert")
                    incrementer_etoiles_places(4, place->getNbEtoiles());
                else incrementer_etoiles_places(0, place->getNbEtoiles());
            }

            else if (constr->get_type_construction() == "carriere") {}
            else {
                if (constr->get_type_construction() == "Caserne") {
                    //Vérifier si est_valide et vérifier la variante :
                    if (constr->est_valide(cite->get_voisins(coord))) {
                        incrementer_points_quartiers(2, etage);
                        if (constr->est_valide_variante(cite->get_voisins(coord), etage) && (variantes[2])) {
                            incrementer_points_quartiers(2, etage);
                            //On ajoute encore des points si la variante est respectée
                        }
                    }
                }
                else if (constr->get_type_construction() == "Temple") {
                    if (constr->est_valide(cite->get_voisins(coord))) {
                        this->incrementer_points_quartiers(3, etage);
                        if (constr->est_valide_variante(cite->get_voisins(coord), etage) && (variantes[3])) {
                            this->incrementer_points_quartiers(3, etage);
                            //On ajoute encore des points si la variante est respectée
                        }
                    }
                }
                else if (constr->get_type_construction() == "Marche") {
                    if (constr->est_valide(cite->get_voisins(coord))) {
                        this->incrementer_points_quartiers(1, etage);
                        if (constr->est_valide_variante(cite->get_voisins(coord), etage) && (variantes[1])) {
                            this->incrementer_points_quartiers(1, etage);
                            //On ajoute encore des points si la variante est respectée
                        }
                    }
                }
                else if (constr->get_type_construction() == "Jardin") {
                    if (constr->est_valide(cite->get_voisins(coord))) {
                        this->incrementer_points_quartiers(4, etage);
                        if (constr->est_valide_variante(cite->get_voisins(coord), etage) && (variantes[4])) {
                            this->incrementer_points_quartiers(4, etage);
                            //On ajoute encore des points si la variante est respectée
                        }
                    }
                }
                else if (constr->get_type_construction() == "Habitation") {
                    Habitation* h = dynamic_cast<Habitation*>(constr);
                    if (h->get_points() >= points_quartiers[0]) {
                        points_quartiers[0] = h->get_points();
                        if (h->est_valide_variante(cite->get_voisins(coord), etage) && (variantes[0])) {
                            points_quartiers[0] = 2 * h->get_points();
                            //On double les points si la variante est respectée
                        }
                    }
                }
            }
        }
    }

    for (int i = 0; i < 5; i++) {
        valeur_score += points_quartiers[i] * etoiles_places[i]; //Calcul du score final
    }
}


void Score::afficher_score() const {
    const int colw = 9;
    const std::string cols = "HMCTJ";

    auto print_border = [&]() {
        std::cout << "+";
        for (int i = 0; i < 5; ++i) std::cout << std::string(colw, '-') << "+";
        std::cout << "\n";
    };

    print_border();

    // Header line
    std::cout << "|";
    for (char c : cols) {
        std::string s(1, c);
        int pad = (colw - (int)s.size()) / 2;
        std::cout << std::string(pad, ' ') << s << std::string(colw - pad - (int)s.size(), ' ') << "|";
    }
    std::cout << "\n";

    print_border();

    // Points (points_quartiers)
    std::cout << "|";
    for (int i = 0; i < 5; ++i) {
        std::string s = "P:" + std::to_string(points_quartiers[i]);
        if ((int)s.size() > colw) s = s.substr(0, colw);
        std::cout << std::setw(colw) << std::right << s << "|";
    }
    std::cout << "\n";

    // Etoiles (etoiles_places)
    std::cout << "|";
    for (int i = 0; i < 5; ++i) {
        std::string s = "E:" + std::to_string(etoiles_places[i]);
        if ((int)s.size() > colw) s = s.substr(0, colw);
        std::cout << std::setw(colw) << std::right << s << "|";
    }
    std::cout << "\n";

    print_border();

    std::cout << "Score total: " << valeur_score << "\n";
}
