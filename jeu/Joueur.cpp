#include "Joueur.h"
#include <vector>
#include <set>
void Joueur::confirmer_emplacement(Chantier& chantier){
    for (size_t i = 0; i < cite->get_position_temporaire().size(); i++) {
        Coordonnee c = cite->get_position_temporaire()[i];
        Hexagone& hex = cite->recherche_hexagone(c);
        Construction* constru = cite->get_tuile_temporaire()->get_constru(i);
        hex.set_est_vide(false);

        if (constru) {
            if (constru->get_type_construction()=="Carrrière"){
                nb_pierres += 1;

			}
            hex.set_etage(hex.get_etage() + 1);

        }

        hex.set_constru(constru);

	}
    chantier.maj_chantier(cite->get_tuile_temporaire());
	cite->maj_cite();

}
void Joueur::placer_tuiles_temporairement(Coordonnee& c1, Coordonnee& c2, Coordonnee& c3, Tuile* t) {

    // Important : Ne pas oublier de catch() dans Jouer.
    if (!cite->contient(c1) || !cite->contient(c2) || !cite->contient(c3))
        throw JoueurException("Coordonnée hors plateau.");
	if (not(trio_coordonnees_voisines(c1, c2, c3))){

        throw JoueurException("Ce ne sont pas 3 coordonnées voisines.");
    }
    else{
        //Vérifier si on ne pose pas dans le vide, si c'est dans la continuité du reste de la Cité :
        bool continuite = false;

        // --- Vérification autour de c1 ---
        for (const Coordonnee& c : c1.get_voisines()) {
            if (!cite->contient(c)) continue;       // 🔥 AJOUT ICI
            if (!cite->recherche_hexagone(c).get_est_vide()) {
                continuite = true;
            }
        }

        // --- Vérification autour de c2 ---
        for (const Coordonnee& c : c2.get_voisines()) {
            if (!cite->contient(c)) continue;       // 🔥 AJOUT ICI
            if (!cite->recherche_hexagone(c).get_est_vide()) {
                continuite = true;
            }
        }

        // --- Vérification autour de c3 ---
        for (const Coordonnee& c : c3.get_voisines()) {
            if (!cite->contient(c)) continue;       // 🔥 AJOUT ICI
            if (!cite->recherche_hexagone(c).get_est_vide()) {
                continuite = true;
            }
        }
        if (not(continuite)){
            throw JoueurException("Impossible de poser ici, il faut que ce soit dans la continuité du reste de la Cité.");
        }
        else {
            Hexagone& h1 = cite->recherche_hexagone(c1);
            Hexagone& h2 = cite->recherche_hexagone(c2);
            Hexagone& h3 = cite->recherche_hexagone(c3);

            //Vérifier si tout les Hexagones sur lesquels on construit sont vides :
            if ((h1.get_est_vide()) && (h2.get_est_vide()) && (h3.get_est_vide())){
                std::vector<Coordonnee> temp = { c1, c2, c3 };
                cite->set_position_temporaire(temp);
            }
            else{
                //Vérification de l'uniformité de l'étage des Hexagones sur lesquelles on construit:
                bool etage_uniforme = (h1.get_etage() == h2.get_etage()) && (h2.get_etage() == h3.get_etage());

                // Vérifier qu'on construit à cheval entre deux tuiles :
                bool a_cheval = ((h1.get_constru())->get_id_mere() != (h2.get_constru())->get_id_mere())
                            || ((h2.get_constru())->get_id_mere() != (h3.get_constru())->get_id_mere())
                            || ((h3.get_constru())->get_id_mere() != (h1.get_constru())->get_id_mere());

                if (not(etage_uniforme)){
                    throw JoueurException("Impossible de construire sur plusieurs étages à la fois.");
                }else if (not(a_cheval)){
                    throw JoueurException("Impossible de superposer deux Tuiles.");
                }else{
                    std::vector<Coordonnee> temp = { c1, c2, c3 };
                    cite->set_position_temporaire(temp);
                }
            }
        }
    }
}

void Joueur::choisir_tuile(int rang, Chantier& chantier) {

	if (chantier.calculer_cout_piocher_tuile(rang) > nb_pierres)
		throw JoueurException("Cette tuile est trop chère.");
	cite->set_tuile_temporaire(chantier.get_tuile(rang));
}
void Joueur::maj_score() {

    auto& chaines = cite->get_habitations();
    int bonus_jardin = 0;
    int bonus_habitation = 0;
    int bonus_temple = 0;
    int bonus_caserne = 0;
    int bonus_marche = 0;

    for (auto& tuple : cite->get_carte()) {

        const Coordonnee& coord = tuple.first;
        Hexagone& hex = cite->recherche_hexagone(coord);
        Construction* constr = hex.get_constru();
        if (constr) {
            if (constr->get_type_construction() == "Place") {
                std::string couleur = dynamic_cast<Place*>(constr)->getCouleur();

                if (couleur == "jaune") // a revoir
                    bonus_marche += 2;
                else if (couleur == "violet")
                    bonus_temple += 2;
                else if (couleur == "rouge")
                    bonus_caserne += 2;
                else if (couleur == "vert")
                    bonus_jardin += 3;
                else bonus_habitation += 1;

            }

            if (constr->est_valide(cite->get_voisins(coord))) {
                score += 1 + hex.get_etage();
            }
        }
    }
    
    

    
    int max = 0;
    for (auto& tuple : chaines) {
        
            if (tuple.second > max)
                max = tuple.second.get_longueur();
        }
    score += max;
    }

