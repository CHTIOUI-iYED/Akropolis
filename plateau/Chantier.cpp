#include "Chantier.h"
#include <iostream>
#include <algorithm>
#include <random>
#include <array> 

using namespace std;

Chantier::Chantier(int nb_joueurs) {
    switch (nb_joueurs) {
    case 2: taille_max_chantier = 4; taille_de_pioche = 37; break;
    case 3: taille_max_chantier = 5; taille_de_pioche = 49; break;
    case 4: taille_max_chantier = 6; taille_de_pioche = 61; break;
    default: throw runtime_error("Nombre de joueurs invalide");
    }

   
    std::random_device rd;
    std::mt19937 g(rd());

    // 1. On découpe en blocs de 3
    std::vector<std::array<TypeConstruction, 3>> blocs;

       
    for (size_t i = 0; i + 2 < element.size(); i += 3) {
         std::array<TypeConstruction, 3> arr;
         arr[0] = element[i];
         arr[1] = element[i + 1];
         arr[2] = element[i + 2];
         blocs.push_back(arr);
        }

     // 2. On mélange les blocs (pas les éléments internes)
     std::shuffle(blocs.begin(), blocs.end(), g);

     // 3. On reconstruit le vecteur
     int index = 0;
     for (auto& bloc : blocs) {
         element[index++] = bloc[0];
         element[index++] = bloc[1];
         element[index++] = bloc[2];}


    // Création de toutes les tuiles
    size_t j = 0;
    for (size_t i = 0; i < static_cast<size_t>(taille_de_pioche); i++) {
        if (j + 2 < element.size()) {
            pioche.push_back(new Tuile(static_cast<int>(i), element[j], element[j + 1], element[j + 2]));
            j += 3;
        }
    }

    // Le chantier commence avec le maximum possible
    taille_chantier = min(taille_max_chantier, (int)pioche.size()); //A REVOIR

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
        tuile_usees.push_back(tuile_a_supprimer);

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

Chantier::~Chantier() {
    for (auto t : pioche)
        delete t;
    for (auto t : tuile_usees)
        delete t;
}