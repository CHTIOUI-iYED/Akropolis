#include "Cite.h"
#include <set>
#include <iostream>
#include <iomanip>
#include <algorithm>
Hexagone& Cite::recherche_hexagone(const Coordonnee& c) const {
    auto it = carte.find(c);
    if (it == carte.end()) {
        throw std::out_of_range("Cite::recherche_hexagone : coordonnee introuvable");
    }
    return *(it->second);
}

Cite::Cite(int longueur, int largeur): tuile_temporaire(nullptr), initiale(-1, TypeConstruction::H,TypeConstruction::K, TypeConstruction::K, TypeConstruction::K)
{
    // Cr�ation du plateau vide
    for (int x = 0; x < longueur; x++) {
        for (int y = 0; y < largeur; y++) {
            carte[{x, y}] = std::make_unique<Hexagone>();
        }
    }

    // Coordonnées du centre
    int cx = longueur / 2;
    int cy = largeur / 2;
    cy++;
    //Coordonnées des 4 hexagones
    std::vector<Coordonnee> pos = {
        {cx, cy},        
        {cx - 1, cy},  
        {cx + 1, cy},   
        {cx, cy-1}    
    };

    carte[pos[0]]->set_constru(initiale.get_constru(0));
    carte[pos[0]]->set_est_vide(false);

    for (int i = 1; i < 4; ++i) {
        carte[pos[i]]->set_constru(initiale.get_constru(i));
        carte[pos[i]]->set_est_vide(false);
    }

};


void Cite::maj_cite(){

	size_t i = 0;

    for (const Coordonnee& c : position_temporaire) {
        Construction* constru = tuile_temporaire->get_constru(i);
        carte.at(c)->set_constru(constru); //on maj l'hexagone
        i++;
    }
 //       //hexagone mis a jour, on met a jour les chaines
 //       //il faut recalculer toutes les chaines


 //       for (auto& tuple : carte) {
 //           Coordonnee coord = tuple.first;
 //           Hexagone& hex = *tuple.second;
 //           if (!hex.get_est_vide()) {
 //               if (hex.get_constru()->get_type_construction() == "Habitation") {

 //                   Habitation* h = dynamic_cast<Habitation*>(hex.get_constru());
 //                   std::vector<Habitation*> voisins = get_hab_voisins(coord);

 //                   // aucun voisin,nouvelle chaîne 
 //                   if (voisins.empty())
 //                   {
 //                       int id = prochain_id_chaine++;
 //                       Chaine_habitation nouvelle(id);
 //                       nouvelle += h;
 //                       nouvelle.set_longueur(nouvelle.get_longueur() + hex.get_etage());
                          // revoir la gestion d'id (pour l'instant statique, c'est mieux de mettre dans cité)
        //                habitations[id] = nouvelle;
        //            }

        //            // au moins un voisin,fusion
        //            else
        //            {
        //                std::set<int> ids_voisines;
        //                for (Habitation* hv : voisins)
        //                    ids_voisines.insert(hv->getChaineMere());

        //                int id_principal = *ids_voisines.begin();
        //                Chaine_habitation& principale = habitations[id_principal];
        //                for (int id : ids_voisines)
        //                {
        //                    if (id != id_principal) {
        //                        principale += habitations[id];
        //                        habitations.erase(id);
        //                    }
        //                }

        //                // ajout de la nouvelle habitation
        //                principale += h;
        //                principale.set_longueur(principale.get_longueur() + hex.get_etage()); //on ajoute le nb d'etage a laquelle l'habitation est située
        //            }
        //        }
        //    }
        //}


   // }
	set_tuile_temporaire(nullptr);
	position_temporaire.clear();

}
void Cite::set_tuile_temporaire(Tuile* t){
	tuile_temporaire = t;
}
void Cite::set_position_temporaire(std::vector<Coordonnee>& c){

	position_temporaire = c;
}

std::vector<Construction*> Cite::get_voisins(const Coordonnee& c) const{
	std::vector<Construction*> constru_voisines;
	const auto& voisins = c.get_voisines();

	for (const Coordonnee& v : voisins) {
        if (contient(v))
		    constru_voisines.push_back(carte.at(v).get()->get_constru());

	}
	return constru_voisines;
}

void Cite::afficher_cite() const {

    int min_x = 0;
    int max_x = 5;
    int min_y = 0;
    int max_y = 5;

    const bool has_temp = (tuile_temporaire != nullptr);

    int hauteur = (max_y - min_y + 1) * 2 + 2;

    // =============================
    //   En-têtes X
    // =============================
    std::cout << "Y\\X|";
    for (int x = min_x; x <= max_x; x++)
        std::cout << std::setw(3) << x << "  ";
    std::cout << "\n";

    std::cout << "---|";
    for (int x = min_x; x <= max_x; x++)
        std::cout << "-----";
    std::cout << "\n";

    // =============================
    //  Boucle principale
    // =============================
    for (int l = 0; l < hauteur; l++) {

        // Affichage axe Y
        if (l % 2 == 0) {
            int display_y = min_y + l / 2;
            if (display_y <= max_y) std::cout << std::setw(3) << display_y << "|";
            else                    std::cout << "   |";
        }
        else {
            std::cout << "   |";
        }

        // Parcours colonnes X
        for (int x = min_x; x <= max_x; x++) {

            // Décalage des colonnes impaires
            int local_line = l;
            if (x % 2 != 0) local_line--;

            int y_grid = min_y + (local_line - 1) / 2;

            // =============================
            // PARTIE HAUTE
            // =============================
            if (local_line == 0) {
                std::cout << " ___ ";
                continue;
            }

            // =============================
            // HORS ZONE
            // =============================
            if (local_line < 0 || y_grid < min_y || y_grid > max_y) {
                std::cout << "     ";
                continue;
            }

            // =============================
            // CORPS DE L'HEXAGONE
            // =============================
            if (local_line % 2 != 0) {

                Coordonnee c(x, y_grid);

                // 1) Tuile temporaire ?
                if (has_temp) {
                    auto it = std::find(position_temporaire.begin(),
                        position_temporaire.end(), c);
                    if (it != position_temporaire.end()) {

                        size_t idx = std::distance(position_temporaire.begin(), it);
                        std::cout << "/";
                        tuile_temporaire->get_constru(idx)->afficher_construction();

                        std::cout << " \\";
                        continue;
                    }
                }

                // 2) Hexagone normal
                if (contient(c)) {
                    std::cout << "/";
                    carte.at(c)->afficher_hexagone();
                    std::cout << "\\";
                }
                else {
                    std::cout << "/   \\";
                }

                continue;
            }

            // =============================
            // BAS DE L’HEXAGONE
            // =============================
            std::cout << "\\___/";
        }

        std::cout << "\n";
    }
}

