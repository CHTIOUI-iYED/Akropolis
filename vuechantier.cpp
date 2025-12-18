#include "vuechantier.h"
#include "jeu/Partie.h" // Pour récupérer le singleton Partie
#include <QLabel>
#include <QVBoxLayout>
#include <QMessageBox>

VueChantier::VueChantier(QWidget *parent) : QWidget(parent) {
    QVBoxLayout* mainLayout = new QVBoxLayout(this);
    // Marges très fines pour gagner de la place
    mainLayout->setContentsMargins(0, 0, 0, 0);

    QLabel* titre = new QLabel("CHANTIER");
    titre->setStyleSheet("font-weight: bold; font-size: 14px; color: #2c3e50;");
    titre->setAlignment(Qt::AlignCenter);
    mainLayout->addWidget(titre);

    QScrollArea* scroll = new QScrollArea();
    scroll->setWidgetResizable(true);
    scroll->setFrameShape(QFrame::NoFrame); // Enlève la bordure moche

    // IMPORTANT : On ne fixe PAS la hauteur du scroll ici (ou alors plus petite)
    // On laisse le layout de VuePartie décider de la hauteur totale

    QWidget* containerTuiles = new QWidget();
    layoutChantier = new QHBoxLayout(containerTuiles);
    layoutChantier->setAlignment(Qt::AlignLeft);
    layoutChantier->setContentsMargins(5, 5, 5, 5); // Un peu d'air autour des tuiles

    scroll->setWidget(containerTuiles);
    mainLayout->addWidget(scroll);
}

void VueChantier::updateChantier() {
    // 1. Nettoyage de l'affichage précédent
    QLayoutItem* item;
    while ((item = layoutChantier->takeAt(0)) != nullptr) {
        if (item->widget()) {
            item->widget()->deleteLater();
        }
        delete item;
    }
    listeVueTuiles.clear();

    // 2. On récupère le chantier
    Chantier* chantier = Partie::get_instance().get_chantier();

    // Si le chantier est vide, on arrête
    if (!chantier) return;

    // 3. On affiche chaque tuile
    for (int i = 0; i < chantier->get_taille(); ++i) {
        Tuile* t = chantier->get_tuile(i);

        // Un conteneur vertical : Tuile en haut, Prix en bas
        QWidget* wrapper = new QWidget();
        QVBoxLayout* vlay = new QVBoxLayout(wrapper);
        vlay->setContentsMargins(0, 0, 0, 0);
        vlay->setSpacing(2); // Petit espace entre tuile et prix

        // --- A. La Tuile (Composée de 3 constructions) ---
        VueTuile* vt = new VueTuile(t, this);
        vt->setFixedSize(100, 100);
        listeVueTuiles.push_back(vt);
        // On connecte le clic sur la tuile à la sélection
        connect(vt, &VueTuile::tuileClicked, this, [this, i](){
            this->onTuileSelectionnee(i);
        });

        // --- B. Le Prix (Juste un petit texte) ---
        int cout = chantier->calculer_cout_piocher_tuile(i);
        QLabel* lblPrix = new QLabel();

        if (cout == 0) {
            lblPrix->setText("Gratuit");
            lblPrix->setStyleSheet("color: green; font-weight: bold; font-size: 12px;");
        } else {
            lblPrix->setText(QString("%1 Pierre%2").arg(cout).arg(cout > 1 ? "s" : ""));
            lblPrix->setStyleSheet("color: #c0392b; font-weight: bold; font-size: 12px;"); // Rouge brique discret
        }
        lblPrix->setAlignment(Qt::AlignCenter);
        lblPrix->setFixedHeight(20);

        // Ajout au layout vertical
        vlay->addWidget(vt);
        vlay->addWidget(lblPrix);

        // On centre le tout
        vlay->setAlignment(Qt::AlignCenter);

        layoutChantier->addWidget(wrapper);
    }
}

// On reçoit l index (envoyé par le lambda dans updateChantier)
// Et on le transmet tout de suite à VuePartie via le signal
void VueChantier::onTuileSelectionnee(int index) {
    for (size_t i = 0; i < listeVueTuiles.size(); ++i) {
        if (i == index) {
            listeVueTuiles[i]->setSelectionnee(true);
        } else {
            listeVueTuiles[i]->setSelectionnee(false);
        }
    }
    emit tuileSelectionnee(index);
}
