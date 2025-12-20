#pragma once

#include <QWidget>
#include <QPushButton>
#include <QLabel>
#include <QLCDNumber>
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QGroupBox>
#include <QComboBox>
#include <QMessageBox>


// --- INCLUSIONS DES SOUS-VUES ---
// Assure-toi que ces fichiers existent (même vides pour l'instant)
#include "vueplateau.h"
#include "vuechantier.h"
#include "vuescore.h"

// --- INCLUSIONS DU BACKEND ---
#include "jeu/Partie.h"
#include "jeu/Joueur.h"

class VuePartie : public QWidget {
    Q_OBJECT // Macro indispensable pour les signaux/slots Qt

public:
    explicit VuePartie(QWidget *parent = nullptr);

    // Méthode appelée pour rafraîchir tout l'affichage (Score, Pierres, Plateau...)
    void updateInterface();

private slots:
    // Les fonctions appelées quand on clique sur les boutons
    void onRotationClicked();
    void onConfirmerClicked();
    void onSauvegarderClicked();
    void onAnnulerClicked();
    void onTuileChantierChoisie(int index);
    void onPlacerClicked();
    void onJoueurVisuelChanged();

private:
    // --- 1. LES SOUS-VUES (Les widgets enfants) ---
    VuePlateau* vuePlateau;   // La zone de gauche (La Cité)
    VueChantier* vueChantier; // La rivière de tuiles
    VueScore* vueScore;       // Le tableau des scores
    QPushButton* btnAnnuler;


    // --- 2. INFORMATIONS JOUEUR (Haut Droite) ---
    QLabel* labelNomJoueur;
    QLCDNumber* lcdPierres;   // Afficheur style "digital" pour les pierres

    // --- 3. BOUTONS D'ACTION (Bas Droite) ---
    QPushButton* btnRotation;
    QPushButton* btnConfirmer;
    QComboBox* comboJoueurVisuel;

    int indexTuileSelectionnee;

    bool tuileEnCoursDePlacement;
    int indexJoueurCourant;

    // --- 4. LAYOUTS (Mise en page) ---
    QHBoxLayout* layoutPrincipal; // Divise la fenêtre en Gauche | Droite
    QVBoxLayout* layoutDroit;     // Organise la colonne de droite verticalement
    QPushButton* btnSauvegarder;
    QPushButton* btnPlacer;
};
