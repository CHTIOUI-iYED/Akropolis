#include "vuechantier.h"
#include "jeu/Partie.h"
#include <QLabel>
#include <QVBoxLayout>

VueChantier::VueChantier(QWidget *parent) : QWidget(parent) {
    QVBoxLayout* mainLayout = new QVBoxLayout(this);
    mainLayout->setContentsMargins(0, 0, 0, 0);

    QLabel* titre = new QLabel("CHANTIER");
    titre->setStyleSheet("font-weight: bold; font-size: 14px; color: #2c3e50;");
    titre->setAlignment(Qt::AlignCenter);
    mainLayout->addWidget(titre);

    QScrollArea* scroll = new QScrollArea();
    scroll->setWidgetResizable(true);
    scroll->setFrameShape(QFrame::NoFrame);

    QWidget* containerTuiles = new QWidget();
    layoutChantier = new QHBoxLayout(containerTuiles);
    layoutChantier->setAlignment(Qt::AlignLeft);
    layoutChantier->setContentsMargins(5, 5, 5, 5);

    scroll->setWidget(containerTuiles);
    mainLayout->addWidget(scroll);
}

void VueChantier::updateChantier() {
    // 1. Nettoyage
    QLayoutItem* item;
    while ((item = layoutChantier->takeAt(0)) != nullptr) {
        if (item->widget()) item->widget()->deleteLater();
        delete item;
    }
    listeVueTuiles.clear(); // On vide la liste

    Chantier* chantier = Partie::get_instance().get_chantier();
    if (!chantier) return;

    // 2. Affichage des tuiles
    for (int i = 0; i < chantier->get_taille(); ++i) {
        Tuile* t = chantier->get_tuile(i);

        QWidget* wrapper = new QWidget();
        QVBoxLayout* vlay = new QVBoxLayout(wrapper);
        vlay->setContentsMargins(0,0,0,0);
        vlay->setSpacing(2);

        VueTuile* vt = new VueTuile(t, this);

        // On stocke la vue dans la liste
        listeVueTuiles.push_back(vt);

        // Connexion du clic
        connect(vt, &VueTuile::tuileClicked, this, [this, i](){
            this->onTuileSelectionnee(i);
        });

        // --- GESTION DU PRIX ---
        int cout = chantier->calculer_cout_piocher_tuile(i);
        QLabel* lblPrix = new QLabel();

        if (cout == 0) {
            lblPrix->setText("Gratuit");
            lblPrix->setStyleSheet("color: green; font-weight: bold; font-size: 12px;");
        } else {
            lblPrix->setText(QString("%1 Pierre%2").arg(cout).arg(cout > 1 ? "s" : ""));
            // ICI : On garde la couleur rouge brique comme tu le souhaitais
            lblPrix->setStyleSheet("color: #c0392b; font-weight: bold; font-size: 12px;");
        }
        lblPrix->setAlignment(Qt::AlignCenter);
        lblPrix->setFixedHeight(20);

        vlay->addWidget(vt);
        vlay->addWidget(lblPrix);
        vlay->setAlignment(Qt::AlignCenter);

        layoutChantier->addWidget(wrapper);
    }
}

void VueChantier::onTuileSelectionnee(int index) {
    // 1. On gère l'affichage du CADRE ROUGE (Exclusif)
    for (size_t i = 0; i < listeVueTuiles.size(); ++i) {
        if ((int)i == index) {
            listeVueTuiles[i]->setSelectionnee(true);  // Celle cliquée s'allume
        } else {
            listeVueTuiles[i]->setSelectionnee(false); // Les autres s'éteignent
        }
    }

    // 2. On notifie VuePartie pour qu'il mette à jour la logique du jeu
    emit tuileSelectionnee(index);
}
void VueChantier::forcerSelection(int index) {
    for (size_t i = 0; i < listeVueTuiles.size(); ++i) {
        if ((int)i == index) {
            listeVueTuiles[i]->setSelectionnee(true);
        } else {
            listeVueTuiles[i]->setSelectionnee(false);
        }
    }
}
