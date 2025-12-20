#include "IA.h"


void IAFacile::jouer_tour(Joueur&j, Chantier& c, const std::vector<bool>& variantes)
{
    j.choisir_tuile(0, c);
    for (const auto& tuple1 : j.get_cite()->get_carte()) {
        const Coordonnee& c1 = tuple1.first;
        const std::vector<Coordonnee>& voisines = c1.get_voisines();
        for (const Coordonnee& c2 : voisines) {
            for (const Coordonnee& c3 : voisines) {
                try {
                    j.placer_tuiles_temporairement(c1, c2, c3, j.get_cite()->get_tuile_temporaire());
                    j.confirmer_emplacement(c);

                    return;
                }
                catch (const JoueurException&) {
                    // Ne rien faire, on essaye la prochaine combinaison
                }
            }
        }
    }
}


    //prend la tuile la moins chère et la plae au meilleur endroit possible 
void IAMoyen::jouer_tour(Joueur& j, Chantier& c, const std::vector<bool>& variantes)
{
    j.choisir_tuile(0, c);

    Score score_initial = j.get_score();
    int score_max = score_initial.get_valeur_score();
    bool coup_trouve = false;

    for (const auto& it : j.get_cite()->get_carte()) {
        const Coordonnee& c1 = it.first;
        const auto& voisines = c1.get_voisines();

        for (const Coordonnee& c2 : voisines) {
            if (c2 == c1) continue;

            for (const Coordonnee& c3 : voisines) {
                if (c3 == c1 || c3 == c2) continue;

                try {
                    Tuile* tuile_temp = j.get_cite()->get_tuile_temporaire();

                    // simulation
                    Score score_temp = score_initial;
                    j.placer_tuiles_temporairement(c1, c2, c3, tuile_temp);
                    score_temp.maj_score(j.get_cite(), variantes);

                    int score_potentiel = score_temp.get_valeur_score();

                    if (score_potentiel > score_max) {
                        score_max = score_potentiel;
                        coup_trouve = true;
                    }
                    else {
                        // rollback du placement temporaire
                        j.get_cite()->set_tuile_temporaire(tuile_temp);
                    }
                }
                catch (const JoueurException&) {}
            }
        }
    }

    if (coup_trouve) {
        // état temporaire = meilleur coup
        j.get_score().maj_score(j.get_cite(), variantes);
        j.confirmer_emplacement(c);
        return;
    }

    // aucun coup meilleur → placement par défaut
    j.confirmer_emplacement(c);
}



void IADifficile::jouer_tour(Joueur& j, Chantier& c, const std::vector<bool>& variantes) {
    bool coup_trouve = false;
    double meilleur_score_combine = -1e9;

    Score score_initial = j.get_score();  // snapshot complet
    Tuile* tuile_initiale = j.get_cite()->get_tuile_temporaire();

    const double k_etoiles = 2.0;       
    const double k_points_quartier = 3.0; 
    const double k_score = 5.0;            
    const double k_pierres = 0.5;          

    for (int i = 0; i < c.get_taille(); i++) {
        if (c.calculer_cout_piocher_tuile(i) > j.get_nb_pierres())
            break;

        try { j.choisir_tuile(i, c); }
        catch (const JoueurException&) { break; }

        Tuile* tuile_temp = j.get_cite()->get_tuile_temporaire();

        for (const auto& it : j.get_cite()->get_carte()) {
            const Coordonnee& c1 = it.first;
            const std::vector<Coordonnee>& voisines = c1.get_voisines();

            for (const Coordonnee& c2 : voisines) {
                if (c2 == c1) continue;

                for (const Coordonnee& c3 : voisines) {
                    if (c3 == c1 || c3 == c2) continue;

                    try {
                        // Simulation sur une copie du score
                        Score score_temp = score_initial;

                        j.placer_tuiles_temporairement(c1, c2, c3, tuile_temp);
                        score_temp.maj_score(j.get_cite(), variantes);

                        const std::array<int, NB_VARIANTES> etoiles = score_temp.get_etoiles_places();
                        const std::array<int, NB_VARIANTES> points_quartiers = score_temp.get_points_quartiers();

                        int gain_pierres = 0;
                        int gain_etoiles = 0;
                        int gain_points_quartier = 0;

                        int indice = 0;
                        for (const Coordonnee& pos : j.get_cite()->get_position_temporaire()) {
                            Hexagone& hex = j.get_cite()->recherche_hexagone(pos);
                            Construction* cons = hex.get_constru();

                            // Carrières recouvertes
                            if (cons && cons->get_type_construction() == "carriere")
                                gain_pierres++;

                            // Places via la tuile
                            Construction* constr_tuile = tuile_temp->get_constru(indice);
                            if (constr_tuile && constr_tuile->get_type_construction() == "Place") {
                                if (Place* place = dynamic_cast<Place*>(constr_tuile)) {
                                    std::string couleur = place->getCouleur();
                                    int idx = -1;
                                    if (couleur == "bleu") idx = 0;
                                    else if (couleur == "jaune") idx = 1;
                                    else if (couleur == "rouge") idx = 2;
                                    else if (couleur == "violet") idx = 3;
                                    else if (couleur == "vert") idx = 4;

                                    if (idx >= 0 && etoiles[idx] == 0) {
                                        gain_etoiles++;
                                        gain_points_quartier += points_quartiers[idx];
                                    }
                                }
                            }
                            indice++;
                        }

                        // calcul du delta de score : evite les diminutions
                        int delta_score = score_temp.get_valeur_score() - score_initial.get_valeur_score();
                        if (delta_score < -2) continue;
                        // calcul du score combiné
                        double score_combine =
                            k_etoiles * gain_etoiles
                            + k_points_quartier * gain_points_quartier
                            + k_score * delta_score
                            + k_pierres * gain_pierres;

                        if (score_combine > meilleur_score_combine) {
                            meilleur_score_combine = score_combine;
                            coup_trouve = true;

                            // mémoriser le meilleur coup

                        }

                        // rollback automatique via snapshot : rien à faire

                    }
                    catch (const JoueurException&) {}
                }
            }
        }
    }

    if (coup_trouve) {
        j.get_score().maj_score(j.get_cite(), variantes);
        j.confirmer_emplacement(c);  // mise à jour du score réelle
        return;
    }

    throw JoueurException("IA bloquée : aucun coup possible");
}


//corrections à apporter
    //ia difficile: on peut optimiser le nombre de pierres aussi


