#include "vuechantier.h"
#include "jeu/Partie.h" // Pour récupérer le singleton Partie
#include <QLabel>
#include <QVBoxLayout>
#include <QMessageBox>

VueChantier::VueChantier(QWidget *parent) : QWidget(parent) {
    // Layout vertical global (Titre + ScrollArea)
    QVBoxLayout* mainLayout = new QVBoxLayout(this);

    QLabel* titre = new QLabel("CHANTIER");
    titre->setStyleSheet("font-weight: bold; font-size: 14px; margin-bottom: 5px;");
    titre->setAlignment(Qt::AlignCenter);
    mainLayout->addWidget(titre);

    // Zone défilante si jamais il y a beaucoup de tuiles (confort visuel)
    QScrollArea* scroll = new QScrollArea();
    scroll->setWidgetResizable(true);
    scroll->setFixedHeight(180); // Hauteur fixe pour le bas de l'écran

    QWidget* containerTuiles = new QWidget();
    layoutChantier = new QHBoxLayout(containerTuiles);
    layoutChantier->setAlignment(Qt::AlignLeft); // Alignement à gauche

    scroll->setWidget(containerTuiles);
    mainLayout->addWidget(scroll);
}

void VueChantier::updateChantier() {
    // 1. Nettoyage de l'affichage précédent
    QLayoutItem* item;
    while ((item = layoutChantier->takeAt(0)) != nullptr) {
        delete item->widget();
        delete item;
    }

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
        vlay->setContentsMargins(2, 2, 2, 2);
        vlay->setSpacing(5); // Petit espace entre tuile et prix

        // --- A. La Tuile (Composée de 3 constructions) ---
        VueTuile* vt = new VueTuile(t, this);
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
    emit tuileSelectionnee(index);
}
