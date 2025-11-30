#include "Chantier.h"
#include <iostream>
#include <algorithm>

using namespace std;

Chantier::Chantier(int nb_joueurs) {
    switch (nb_joueurs) {
    case 2: taille_max_chantier = 4; taille_de_pioche = 37; break;
    case 3: taille_max_chantier = 5; taille_de_pioche = 49; break;
    case 4: taille_max_chantier = 6; taille_de_pioche = 61; break;
    default: throw runtime_error("Nombre de joueurs invalide");
    }

    // Création de toutes les tuiles
    int j = 0;
    for (int i = 0; i < taille_de_pioche; i++) {
        pioche.push_back(new Tuile(i, element[j], element[j + 1], element[j + 2]));
        j = (j + 3) % element.size();
    }

    // Le chantier commence avec le maximum possible
    taille_chantier = min(taille_max_chantier, (int)pioche.size());
}

int Chantier::calculer_cout_piocher_tuile(int i) const {
    if (i < 0 || i >= taille_chantier) {
        cerr << "Indice hors de l'intervalle [0," << taille_chantier - 1 << "]\n";
        return -1;
    }
    return i;
}

void Chantier::afficher_chantier() const {
    cout << "Rivière :" << endl;
    int limite = min(taille_chantier, (int)pioche.size());
    for (int i = 0; i < limite; i++) {
        cout << "Tuile: " << i << " cout = " << i << endl;
        pioche[i]->afficher_tuile();
    }
}

void Chantier::maj_chantier(Tuile* tuile_a_supprimer) {
    auto it = find(pioche.begin(), pioche.end(), tuile_a_supprimer);
    if (it != pioche.end()) {
        pioche.erase(it);

        // Diminution normale du chantier
        if (taille_chantier > 2) {
            taille_chantier--;
        }
        else {
            // Si le chantier tombe à 1 tuile, on le refill immédiatement
            taille_chantier = min(taille_max_chantier, (int)pioche.size()); //vraiment nécessaire?
        }
    }
}

bool Chantier::est_vide() const {
    return pioche.size() < 2;
}
