#include "VueMenue.h"
#include <QVBoxLayout>
#include <QLabel>
#include <QFormLayout>

VueMenu::VueMenu(QWidget *parent) : QWidget(parent) {
    QVBoxLayout* mainLayout = new QVBoxLayout(this);

    // Titre
    QLabel* titre = new QLabel("AKROPOLIS", this);
    titre->setAlignment(Qt::AlignCenter);
    titre->setStyleSheet("font-size: 30px; font-weight: bold; color: #2c3e50;");
    mainLayout->addWidget(titre);

    // --- Nouvelle Partie ---
    QGroupBox* boxNouvelle = new QGroupBox("Nouvelle Partie", this);
    QVBoxLayout* layoutNouvelle = new QVBoxLayout(boxNouvelle);

    // Nb Joueurs
    groupNbJoueurs = new QGroupBox("Nombre de joueurs");
    QHBoxLayout* layoutNb = new QHBoxLayout(groupNbJoueurs);
    radio2Joueurs = new QRadioButton("2");
    radio3Joueurs = new QRadioButton("3");
    radio4Joueurs = new QRadioButton("4");
    radio2Joueurs->setChecked(true);
    layoutNb->addWidget(radio2Joueurs);
    layoutNb->addWidget(radio3Joueurs);
    layoutNb->addWidget(radio4Joueurs);
    layoutNouvelle->addWidget(groupNbJoueurs);

    // Variante
    checkVariante = new QCheckBox("Activer les variantes");
    layoutNouvelle->addWidget(checkVariante);

    // Nom Joueur
    inputNomJoueur = new QLineEdit();
    inputNomJoueur->setPlaceholderText("Entrez votre nom...");
    layoutNouvelle->addWidget(new QLabel("Nom du joueur :"));
    layoutNouvelle->addWidget(inputNomJoueur);

    // Mode Solo
    groupModeSolo = new QGroupBox("Mode Solo (Illustre Architecte)");
    QHBoxLayout* layoutSolo = new QHBoxLayout(groupModeSolo);
    radioSoloFacile = new QRadioButton("Facile");
    radioSoloDifficile = new QRadioButton("Difficile");
    layoutSolo->addWidget(radioSoloFacile);
    layoutSolo->addWidget(radioSoloDifficile);
    groupModeSolo->setCheckable(true); // On peut décocher tout le groupe si pas solo
    groupModeSolo->setChecked(false);
    layoutNouvelle->addWidget(groupModeSolo);

    // Bouton Lancer
    btnLancer = new QPushButton("LANCER LA PARTIE");
    btnLancer->setStyleSheet("background-color: #27ae60; color: white; padding: 10px;");
    layoutNouvelle->addWidget(btnLancer);

    mainLayout->addWidget(boxNouvelle);

    // --- Reprendre Partie ---
    btnReprendre = new QPushButton("Reprendre une partie");
    mainLayout->addWidget(btnReprendre);

    // Connexion
    connect(btnLancer, &QPushButton::clicked, this, &VueMenu::signalLancerPartie);
}
