#include "VuePartie.h"
#include "VueChantier.h"
#include "VueScore.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGridLayout>

VuePartie::VuePartie(QWidget *parent) : QWidget(parent) {
    // Layout principal : Horizontal (Plateau à gauche, Infos à droite) ou Vertical
    QHBoxLayout* mainLayout = new QHBoxLayout(this);

    // --- Colonne de Gauche : Plateau + Chantier ---
    QVBoxLayout* gaucheLayout = new QVBoxLayout();

    // 1. Vue Plateau (prend le max de place)
    vuePlateau = new VuePlateau(this);
    gaucheLayout->addWidget(vuePlateau, 1); // Stretch factor 1

    // 2. Vue Chantier (en bas)
    vueChantier = new QWidget();
    vueChantier->setStyleSheet("background-color: #ddd; border-top: 2px solid #555;");
    setupChantier();
    gaucheLayout->addWidget(vueChantier, 0); // Stretch factor 0 (taille fixe)

    mainLayout->addLayout(gaucheLayout, 3); // La partie gauche prend 3/4 de la largeur

    // --- Colonne de Droite : Infos + Score + Actions ---
    QVBoxLayout* droiteLayout = new QVBoxLayout();

    // Infos Joueur
    labelInfoJoueur = new QLabel("Joueur: Paul\nPierres: 3");
    labelInfoJoueur->setStyleSheet("font-size: 16px; font-weight: bold;");
    droiteLayout->addWidget(labelInfoJoueur);

    // Tableau Score
    vueScore = new QWidget();
    setupScore();
    droiteLayout->addWidget(vueScore);

    // Boutons Actions
    btnRotation = new QPushButton("Rotation");
    btnConfirmer = new QPushButton("Confirmer");
    btnConfirmer->setStyleSheet("background-color: orange; font-weight: bold;");

    droiteLayout->addStretch(); // Pousse les boutons vers le bas
    droiteLayout->addWidget(btnRotation);
    droiteLayout->addWidget(btnConfirmer);

    mainLayout->addLayout(droiteLayout, 1); // La partie droite prend 1/4
}

void VuePartie::setupChantier() {
    // On récupère le layout du conteneur (ou on en crée un s'il n'existe pas)
    QHBoxLayout* layout = new QHBoxLayout(vueChantier);

    // On efface les marges pour que ça colle bien aux bords
    layout->setContentsMargins(0, 0, 0, 0);

    // On crée notre widget complexe VueChantier
    VueChantier* vraiChantier = new VueChantier(this);

    // On l'ajoute dans la zone prévue
    layout->addWidget(vraiChantier);
}

void VuePartie::setupScore() {
    // On crée un layout vertical pour la zone de score
    QVBoxLayout* layout = new QVBoxLayout(vueScore);

    // Titre
    QLabel* titre = new QLabel("--- SCORE ---");
    titre->setAlignment(Qt::AlignCenter);
    titre->setStyleSheet("font-weight: bold; margin-bottom: 5px;");
    layout->addWidget(titre);

    // On crée notre tableau VueScore
    VueScore* tableauScore = new VueScore(this);

    // On l'ajoute
    layout->addWidget(tableauScore);
}
