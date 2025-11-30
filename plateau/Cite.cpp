#include "Cite.h"
#include <set>
#include <iostream>
Hexagone& Cite::recherche_hexagone(const Coordonnee& c) const {
    auto it = carte.find(c);
    if (it == carte.end()) {
        throw std::out_of_range("Cite::recherche_hexagone : coordonnee introuvable");
    }
    return *(it->second);
}
Cite::Cite(int longueur, int largeur): tuile_temporaire(nullptr)
{
    // Création du plateau vide
    for (int x = 0; x < longueur; ++x) {
        for (int y = 0; y < largeur; ++y) {
            carte[{x, y}] = std::make_unique<Hexagone>();
        }
    }

    // Coordonnées du centre
    int cx = longueur / 2;
    int cy = largeur / 2;

    // Coordonnées des 5 hexagones
    std::vector<Coordonnee> pos = {
        {cx, cy},       
        {cx, cy - 1},   
        {cx - 1, cy},   
        {cx + 1, cy},   
        {cx, cy + 1}    
    };

    // Pas de tuile, pas d'ID mère
    carte[pos[0]]->set_constru(new Habitation(-1));
    carte[pos[0]]->set_est_vide(false);

    for (int i = 1; i < 5; ++i) {
        carte[pos[i]]->set_constru(new Carriere(-1));
        carte[pos[i]]->set_est_vide(false);
    }

    }


void Cite::maj_cite(){

	//changer étage hexagone
	size_t i = 0;
    habitations.clear();

    for (const Coordonnee& c : position_temporaire) {
        Construction* constru = tuile_temporaire->get_constru(i);
        carte.at(c)->set_constru(constru); //on maj l'hexagone
        i++;
        //hexagone mis a jour, on met a jour les chaines
        //il faut recalculer toutes les chaines


        for (auto& tuple : carte) {
            Coordonnee coord = tuple.first;
            Hexagone& hex = *tuple.second;
            if (!hex.get_est_vide()) {
                if (hex.get_constru()->get_type_construction() == "Habitation") {

                    Habitation* h = dynamic_cast<Habitation*>(hex.get_constru());
                    std::vector<Habitation*> voisins = get_hab_voisins(coord);

                    // aucun voisin,nouvelle chaîne 
                    if (voisins.empty())
                    {
                        Chaine_habitation nouvelle;
                        nouvelle += h;
                        nouvelle.set_longueur(nouvelle.get_longueur() + hex.get_etage());
                        int id = nouvelle.get_id_chaine();  // revoir la gestion d'id (pour l'instant statique, c'est mieux de mettre dans cité)
                        habitations[id] = nouvelle;
                    }

                    // au moins un voisin,fusion
                    else
                    {
                        std::set<int> ids_voisines;
                        for (Habitation* hv : voisins)
                            ids_voisines.insert(hv->getChaineMere());

                        int id_principal = *ids_voisines.begin();
                        Chaine_habitation& principale = habitations[id_principal];
                        for (int id : ids_voisines)
                        {
                            if (id != id_principal) {
                                principale += habitations[id];
                                habitations.erase(id);
                            }
                        }

                        // ajout de la nouvelle habitation
                        principale += h;
                        principale.set_longueur(principale.get_longueur() + hex.get_etage()); //on ajoute le nb d'etage a laquelle l'habitation est située
                    }
                }
            }
        }


    }
	set_tuile_temporaire(nullptr);
	position_temporaire.clear();

}
void Cite::set_tuile_temporaire(Tuile* t){
	tuile_temporaire = t;
}
void Cite::set_position_temporaire(std::vector<Coordonnee>& c){

	position_temporaire = c;
}
std::vector<Habitation*> Cite::get_hab_voisins(const Coordonnee& c) const {
    std::vector<Habitation*> hab_voisins;
    const auto& voisins = c.get_voisines();

    for (const Coordonnee& v : voisins) {
        if (v.getX() < 5 && v.getY() < 5) {
            auto hex = carte.at(v).get();
            auto constru = hex->get_constru();
            if (constru && constru->get_type_construction() == "Habitation") {
                hab_voisins.push_back(dynamic_cast<Habitation*>(constru));
            }
        }
    }
    return hab_voisins;
}

std::vector<Construction*> Cite::get_voisins(const Coordonnee& c) const{
	std::vector<Construction*> hex_voisins;
	const auto& voisins = c.get_voisines();

	for (const Coordonnee& v : voisins) {
        if (contient(v)) 
		    hex_voisins.push_back(carte.at(v).get()->get_constru());

	}
	return hex_voisins;
}

void Cite::afficher_cite() const {

    for (int y = 0; y < 5; y++) {
        if (y % 2 != 0) std::cout << " "; // décale les lignes impaires
        for (int x = 0; x < 5; x++) {

            Coordonnee c(x, y);//obliger de créer à chaque fois?
			//afichage si tuile temporaire
            if (tuile_temporaire) {
                auto it = std::find(position_temporaire.begin(), position_temporaire.end(), c);
                if (it != position_temporaire.end()) {
                    size_t index = std::distance(position_temporaire.begin(), it);
                    Construction* constru_temp = tuile_temporaire->get_constru(index);

                    // Exemple d'affichage du type de construction
                    std::cout << constru_temp->get_type_construction();
                }
                else if (carte.at(c)->get_est_vide())
                    std::cout << "." << " ";
                else
                    std::cout << carte.at(c)->get_constru()->get_type_construction() << " ";

            }

        }
        std::cout << std::endl;
    }
}

