#include "vuepartie.h"
#include <QMessageBox>
#include <QString>
#include <iostream>
#include <QApplication>
#include "exceptions/JoueurException.h"

VuePartie::VuePartie(QWidget *parent) : QWidget(parent) {

    // --- 1. CONFIGURATION VISUELLE (LAYOUTS) ---
    layoutPrincipal = new QHBoxLayout(this);

    // ==========================================
    // A. COLONNE DE GAUCHE (Plateau + Chantier)
    // ==========================================
    QVBoxLayout* layoutGauche = new QVBoxLayout();

    // 1. Le Plateau (prend 80% de la hauteur à gauche)
    vuePlateau = new VuePlateau(this);
    layoutGauche->addWidget(vuePlateau, 4);

    // 2. Le Chantier (prend 20% de la hauteur à gauche)
    // C'est ici qu'on le place maintenant, juste en dessous du plateau
    vueChantier = new VueChantier(this);
    layoutGauche->addWidget(vueChantier, 1);

    connect(vueChantier, &VueChantier::tuileSelectionnee, this, &VuePartie::onTuileChantierChoisie);

    // On ajoute la colonne de gauche au layout principal (75% de la largeur totale)
    layoutPrincipal->addLayout(layoutGauche, 3);


    // ==============================================
    // B. COLONNE DE DROITE (Infos + Score + Boutons)
    // ==============================================
    layoutDroit = new QVBoxLayout();

    // 1. Infos du Joueur (Nom + Pierres)
    QGroupBox* boxInfos = new QGroupBox("Joueur Actif");
    QVBoxLayout* layoutInfos = new QVBoxLayout(boxInfos);

    labelNomJoueur = new QLabel("Nom: -");
    labelNomJoueur->setStyleSheet("font-weight: bold; font-size: 16px; color: #2c3e50;");

    QHBoxLayout* layoutPierres = new QHBoxLayout();
    layoutPierres->addWidget(new QLabel("Pierres :"));
    lcdPierres = new QLCDNumber();
    lcdPierres->setSegmentStyle(QLCDNumber::Flat);
    layoutPierres->addWidget(lcdPierres);

    layoutInfos->addWidget(labelNomJoueur);
    layoutInfos->addLayout(layoutPierres);
    layoutDroit->addWidget(boxInfos);

    // 2. Score
    vueScore = new VueScore(this);
    layoutDroit->addWidget(vueScore);

    // (Note : vueChantier a été déplacé à gauche, on ne l'ajoute plus ici)

    // 3. Boutons de Jeu (Rotation / Confirmer)
    btnRotation = new QPushButton("Pivoter Tuile");
    btnConfirmer = new QPushButton("CONFIRMER POSE");

    // Style
    btnRotation->setStyleSheet("background-color: #e67e22; color: white; font-weight: bold; padding: 8px; border-radius: 5px;");
    btnConfirmer->setStyleSheet("background-color: #27ae60; color: white; font-weight: bold; padding: 8px; border-radius: 5px;");

    layoutDroit->addWidget(btnRotation);
    layoutDroit->addWidget(btnConfirmer);

    // 4. Bouton Annuler
    btnAnnuler = new QPushButton("ANNULER CHOIX");
    btnAnnuler->setStyleSheet("background-color: #e74c3c; color: white; font-weight: bold;");
    btnAnnuler->setEnabled(false); // Désactivé au début
    layoutDroit->addWidget(btnAnnuler);

    // 5. Bouton Sauvegarder (Tout en bas)
    // Ajout d'un espace extensible pour pousser le bouton sauvegarder vers le bas si besoin
    layoutDroit->addStretch();

    btnSauvegarder = new QPushButton("Sauvegarder et Quitter");
    btnSauvegarder->setStyleSheet("background-color: #c0392b; color: white;"); // Rouge foncé
    layoutDroit->addWidget(btnSauvegarder);

    // On ajoute la colonne de droite au layout principal (25% de la largeur totale)
    layoutPrincipal->addLayout(layoutDroit, 1);


    // --- 2. CONNEXIONS (SIGNALS & SLOTS) ---
    connect(btnRotation, &QPushButton::clicked, this, &VuePartie::onRotationClicked);
    connect(btnConfirmer, &QPushButton::clicked, this, &VuePartie::onConfirmerClicked);
    connect(btnAnnuler, &QPushButton::clicked, this, &VuePartie::onAnnulerClicked);
    connect(btnSauvegarder, &QPushButton::clicked, this, &VuePartie::onSauvegarderClicked);

    // États initiaux
    btnConfirmer->setEnabled(false);
    btnRotation->setEnabled(false);
    tuileEnCoursDePlacement = false;
    indexJoueurCourant = 0;

    // Premier rafraîchissement (commenté pour éviter le crash au démarrage tant que la partie n'est pas lancée)
    // updateInterface();
}

void VuePartie::onConfirmerClicked() {
    try {
        Partie& partie = Partie::get_instance();
        Joueur* joueur = partie.get_joueurs()[indexJoueurCourant];

        // 1. Appel au Backend (Ton fichier Joueur.cpp)
        joueur->confirmer_emplacement(*partie.get_chantier());

        // 2. Changement de joueur (Gestion locale car Partie.cpp n'a pas la méthode)
        indexJoueurCourant++;
        if (indexJoueurCourant >= partie.getNbJoueurs()) {
            indexJoueurCourant = 0; // Retour au premier joueur
        }

        // 3. Mise à jour visuelle
        updateInterface();
        QMessageBox::information(this, "Succès", "Tuile posée !");

    } catch (std::exception& e) {
        QMessageBox::warning(this, "Erreur", e.what());
    }
}

void VuePartie::onAnnulerClicked() {
    Partie& partie = Partie::get_instance();
    Joueur* joueur = partie.get_joueurs()[indexJoueurCourant];

    // Appel au Backend (Ton fichier Joueur.cpp a cette méthode qui met null)
    joueur->changer_tuile();

    updateInterface();
}

void VuePartie::onRotationClicked() {
    Partie& partie = Partie::get_instance();
    Joueur* joueur = partie.get_joueurs()[indexJoueurCourant];

    // Appel au Backend (Ton fichier Joueur.cpp utilise ça)
    joueur->tourner_tuile_temporaire();

    vuePlateau->update();
}

void VuePartie::updateInterface() {
    Partie& partie = Partie::get_instance();
    if (partie.get_joueurs().empty()) return;

    // CORRECTION : On utilise l'index géré par la Vue
    Joueur* joueur = partie.get_joueurs()[indexJoueurCourant];

    if (joueur) {
        labelNomJoueur->setText("Architecte : " + QString::fromStdString(joueur->getNom()));
        lcdPierres->display(joueur->get_nb_pierres());

        // Mise à jour des vues
        vueChantier->updateChantier();
        // On donne la cité du joueur courant au plateau
        vuePlateau->setCite(joueur->get_cite());
        vuePlateau->update();

        // Gestion des boutons selon l'état de la tuile temporaire
        // DANS TON BACKEND : on vérifie via get_cite()->get_tuile_temporaire()
        if (joueur->get_cite()->get_tuile_temporaire() != nullptr) {
            btnConfirmer->setEnabled(true);
            btnRotation->setEnabled(true);
            btnAnnuler->setEnabled(true);
            vueChantier->setEnabled(false);
        } else {
            btnConfirmer->setEnabled(false);
            btnRotation->setEnabled(false);
            btnAnnuler->setEnabled(false);
            vueChantier->setEnabled(true);
        }
    }
}
void VuePartie::onSauvegarderClicked() {
    // Code simple pour l'instant
    QMessageBox::information(this, "Sauvegarde", "Fonctionnalité de sauvegarde à venir !");

    // Si tu veux quitter après :
    // QApplication::quit();
}

void VuePartie::onTuileChantierChoisie(int index) {
    try {
        Partie& partie = Partie::get_instance();
        // On récupère le joueur grâce à ton index géré dans VuePartie
        Joueur* joueur = partie.get_joueurs()[indexJoueurCourant];

        // APPEL AU BACKEND : Le joueur tente de prendre la tuile n° index
        joueur->choisir_tuile(index, *partie.get_chantier());

        // Si ça marche (pas d'exception), on met à jour l'interface
        updateInterface();

    } catch (std::exception& e) {
        // Si pas assez de pierres, le backend lance une erreur qu'on affiche ici
        QMessageBox::warning(this, "Action Impossible", e.what());
    }
}
