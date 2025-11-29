#include "Chantier.h"
#include <iostream>

using namespace std; //si je l'ai mis dans Chantier.h, est ce qu'on est obliger de le remettre ?

int Chantier::calculer_cout_piocher_tuile(int i) const {
    if (i < 0 || i >= taille_de_pioche) {
        cerr << "indice hors de l'intervalle [0,4]\n";
        return -1; //"erreur"
    }

    return i;
}


void Chantier::afficher_chantier() const {
    cout << "Rivière :\n";
    for (int i = 0; i < taille_chantier; ++i) { // revoir ça
        cout << "Tuile: " << i + 1 << " cout = " << i << std::endl;
        pioche[i]->afficher_tuile();
    }
}



//void Chantier::maj_chantier(int indice_tuille) {
//    pioche.erase(pioche.begin() + indice_tuille);
//    taille_chantier -= 1;
//    if (taille_chantier < 2) {
//        if (taille_de_pioche == 1) {
//            cout << "pioche vide jeu terminer";
//        }
//        else if (taille_de_pioche > 1) {
//            taille_chantier = taille_max_chantier;
//        }
//    }
//}

void Chantier::maj_chantier(Tuile* tuile_a_supprimer) {
    // Chercher la tuile dans la pioche
    auto it = std::find(pioche.begin(), pioche.end(), tuile_a_supprimer);

    if (it != pioche.end()) {
        pioche.erase(it);
        taille_chantier -= 1;

        if (taille_chantier < 2) {
            if (taille_de_pioche == 1) {
                std::cout << "Pioche vide, jeu terminé\n";
            }
            else if (taille_de_pioche > 1) {
                taille_chantier = taille_max_chantier;
            }
        }
    }
}


Chantier::Chantier(int nb_jouers)

{
    switch (nb_jouers) {
    case 2: { taille_de_pioche = 37; break; }
    case 3: { taille_de_pioche = 49; break; }
    case 4: { taille_de_pioche = 61; break; }
    }

    switch (nb_jouers) {
    case 2: { taille_max_chantier = 4; taille_chantier = 4; break; }
    case 3: { taille_max_chantier = 5; taille_chantier = 5; break; }
    case 4: { taille_max_chantier = 6; taille_chantier = 6; break; }
    }

    int j = 0;
    for (int i = 0; i < taille_max_chantier; i++) {

        pioche.push_back(
            new Tuile(
                i,
                element[j],
                element[j + 1],
                element[j + 2]
            )
        );
        j += 3;
    }
}
bool Chantier::est_vide() const {
    if (pioche.size() < 2) {
        std::cout << "vide";
        return true;
    }
    return false;
}