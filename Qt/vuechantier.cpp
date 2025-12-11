#include "VueChantier.h"
#include <QLabel>

VueChantier::VueChantier(QWidget *parent) : QWidget(parent) {
    QVBoxLayout* mainLayout = new QVBoxLayout(this);

    // Titre
    QLabel* titre = new QLabel("RIVIÈRE (CHANTIER)", this);
    titre->setStyleSheet("font-weight: bold; color: #333;");
    mainLayout->addWidget(titre);

    // Zone horizontale pour les tuiles
    layoutTuiles = new QHBoxLayout();
    layoutTuiles->setAlignment(Qt::AlignLeft);
    mainLayout->addLayout(layoutTuiles);

    // Initialisation test
    initialiserChantier(5);
}

void VueChantier::initialiserChantier(int nbTuiles) {
    // Vide l'existant (utile pour le refresh plus tard)
    // ... (code de nettoyage à ajouter plus tard)

    for(int i = 0; i < nbTuiles; ++i) {
        VueTuile* t = new VueTuile(i, i, this); // Id=i, Cout=i
        layoutTuiles->addWidget(t);
        tuiles.push_back(t);

        // Connexion du signal interne
        connect(t, &VueTuile::tuileClicked, this, &VueChantier::gestionClicTuile);
    }
}

void VueChantier::gestionClicTuile(int id) {
    // Désélectionne tout le monde
    for(auto t : tuiles) {
        t->setSelectionnee(false);
    }
    // Sélectionne celui cliqué (on triche en utilisant l'index comme ID pour l'instant)
    if(id >= 0 && id < tuiles.size()) {
        tuiles[id]->setSelectionnee(true);
    }
}
