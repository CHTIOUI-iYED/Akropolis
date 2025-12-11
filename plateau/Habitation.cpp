#include "Habitation.h"
#include <vector>
#include<iostream>

bool Habitation::est_valide_variante(const std::vector<Construction*>& voisins, const int etage) const {
    return (points > 10);
}
std::string Habitation::get_type_construction() const {
    return "Habitation";
}

void Habitation::afficher_construction() const {
    std::cout << "H ";
    return;
}

bool Habitation::est_valide(const std::vector<Construction*>& voisins) const {
        // Pour que Habitation ne devienne pas une classe abstraite
        return true;
    }

void Habitation::update_id_chaine(int id) {
        Habitation* actuelle = this;
        while (actuelle->get_suivante() != nullptr) {
            actuelle->set_id_chaine(id);
            actuelle = actuelle->get_suivante();
        }
        actuelle->set_id_chaine(id);
    }

void Habitation::augmenter_points(int valeur){
        Habitation* suivante_temporaire = this->get_suivante();

        while (suivante_temporaire != nullptr){
            suivante_temporaire->set_points(suivante_temporaire->get_points() + valeur);
            suivante_temporaire = suivante_temporaire->get_suivante();
        }
    }

Habitation* Habitation::trouver_bout_chaine() {
        Habitation* actuelle = this;
        while (actuelle->get_suivante() != nullptr) {
            actuelle = actuelle->get_suivante();
        }
        return actuelle;
    }

void Habitation::rejoindre_des_chaines(const std::vector<Construction*>& voisins, int etage) {
        this->set_points(etage);
        for (Construction* voisin : voisins) {
            if (voisin) {
                if (voisin->get_type_construction() == "Habitation") {
                    Habitation* h_voisin = dynamic_cast<Habitation*>(voisin);
                    if (h_voisin) {
                        if (h_voisin->get_id_chaine() == this->get_id_chaine()) {
                            continue; // Déjà dans la même chaîne
                        }
                        else {
                            this->augmenter_points(h_voisin->get_points());
                            h_voisin->augmenter_points(this->get_points());
                            this->trouver_bout_chaine()->set_suivante(h_voisin);
                            this->update_id_chaine(h_voisin->get_id_chaine());
                        }
                    }
                }
            }
        }
    }
