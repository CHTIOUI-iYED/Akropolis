#include "Joueur.h"
#include <vector>
#include <set>
#include <iostream>
void Joueur::confirmer_emplacement(Chantier& chantier){
    for (size_t i = 0; i < cite->get_position_temporaire().size(); i++) {
        Coordonnee c = cite->get_position_temporaire()[i];
        Hexagone& hex = cite->recherche_hexagone(c);
        Construction* ancienne_constru = hex.get_constru();
        Construction* constru = cite->get_tuile_temporaire()->get_constru(i);
        hex.set_est_vide(false);

        if (ancienne_constru) {
            if (ancienne_constru->get_type_construction()=="carriere"){
                nb_pierres += 1;
			}
            hex.set_etage(hex.get_etage() + 1);
        }

        if (constru){
            if (constru->get_type_construction()=="Habitation"){
                Habitation* h = dynamic_cast<Habitation*>(constru);
                h->rejoindre_des_chaines(cite->get_voisins(c), hex.get_etage());

                hex.set_constru(h);
            }else{
                hex.set_constru(constru);
            }
        }else{
            hex.set_constru(nullptr); //Il faudrait raise une erreur ici noramlement
        }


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
            if (!cite->contient(c)) continue; 
            if (!cite->recherche_hexagone(c).get_est_vide()) {
                continuite = true;
            }
        }

        // --- Vérification autour de c2 ---
        for (const Coordonnee& c : c2.get_voisines()) {
            if (!cite->contient(c)) continue;   
            if (!cite->recherche_hexagone(c).get_est_vide()) {
                continuite = true;
            }
        }

        // --- Vérification autour de c3 ---
        for (const Coordonnee& c : c3.get_voisines()) {
            if (!cite->contient(c)) continue; 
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
            std::cout << "h1 vide ? " << h1.get_est_vide() << "\n";
            std::cout << "h2 vide ? " << h2.get_est_vide() << "\n";
            std::cout << "h3 vide ? " << h3.get_est_vide() << "\n";

            //Vérifier si tout les Hexagones sur lesquels on construit sont vides :
            if ((h1.get_est_vide()) && (h2.get_est_vide()) && (h3.get_est_vide())){
                std::vector<Coordonnee> temp = { c1, c2, c3 };
                cite->set_position_temporaire(temp);
            }
            else{
                //Vérification de l'uniformité de l'étage des Hexagones sur lesquelles on construit:
                bool etage_uniforme = (h1.get_etage() == h2.get_etage()) && (h2.get_etage() == h3.get_etage());

                // Vérifier qu'on construit à cheval entre deux tuiles :
                Construction* cons1 = h1.get_constru();
                Construction* cons2 = h2.get_constru();
                Construction* cons3 = h3.get_constru();

                bool a_cheval = false;

                if (cons1 && cons2 && cons3) {
                    a_cheval = (cons1->get_id_mere() != cons2->get_id_mere())
                        || (cons2->get_id_mere() != cons3->get_id_mere())
                        || (cons3->get_id_mere() != cons1->get_id_mere());
                }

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

void Joueur::changer_tuile() {
	cite->set_tuile_temporaire(nullptr);
}