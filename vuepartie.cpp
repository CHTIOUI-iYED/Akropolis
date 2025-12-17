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
    vuePlateau = new VuePlateau(nullptr, this);
    layoutGauche->addWidget(vuePlateau, 1);
    // 2. Le Chantier (prend 20% de la hauteur à gauche)
    // C'est ici qu'on le place maintenant, juste en dessous du plateau
    vueChantier = new VueChantier(this);
    vueChantier->setFixedHeight(160);
    layoutGauche->addWidget(vueChantier, 0);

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

    btnPlacer = new QPushButton("PLACER / VÉRIFIER");
    btnPlacer->setStyleSheet("background-color: #3498db; color: white; font-weight: bold; padding: 8px; border-radius: 5px;");
    layoutDroit->addWidget(btnPlacer);
    connect(btnPlacer, &QPushButton::clicked, this, &VuePartie::onPlacerClicked);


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
    btnPlacer->setEnabled(false);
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

    // 1. On récupère la tuile temporaire depuis la Cité du joueur
    Tuile* tuileTemp = joueur->get_cite()->get_tuile_temporaire();

    if (tuileTemp != nullptr) {
        // 2. On appelle la méthode de rotation directement sur l'objet Tuile
        // (C'est celle que tu as montrée dans Tuile.cpp)
        tuileTemp->rotation_tuile(1);

        // 3. IMPORTANT : On demande au plateau de se redessiner
        // Cela va forcer la relecture de l'ordre des constructions (0, 1, 2) qui a changé
        vuePlateau->recreerInterface();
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

void VuePartie::onPlacerClicked() {
    Partie& partie = Partie::get_instance();
    Joueur* joueur = partie.get_joueurs()[indexJoueurCourant];

    // 1. Récupérer les coordonnées sélectionnées sur le plateau (les contours rouges)
    std::vector<Coordonnee> selection = vuePlateau->getSelection();

    // 2. Vérifier qu'on a bien 3 hexagones
    if (selection.size() != 3) {
        QMessageBox::warning(this, "Attention", "Vous devez sélectionner exactement 3 cases sur le plateau.");
        return;
    }

    // 3. Récupérer la tuile qu'on a en main
    Tuile* tuileMain = joueur->get_cite()->get_tuile_temporaire();
    if (!tuileMain) {
        QMessageBox::warning(this, "Attention", "Aucune tuile sélectionnée dans le chantier.");
        return;
    }

    // 4. Appel au Backend : placer_tuiles_temporairement
    try {
        // On appelle la méthode du backend qui vérifie les règles (adjacence, vide, etc.)
        joueur->placer_tuiles_temporairement(
            selection[0],
            selection[1],
            selection[2],
            tuileMain
            );

        // Si on arrive ici, c'est que ça a marché (pas d'exception)

        // On met à jour l'affichage pour voir la tuile posée sur le plateau
        updateInterface();

        // On active le bouton confirmer car le placement est valide
        btnConfirmer->setEnabled(true);

    } catch (JoueurException& e) {
        // Si le placement est interdit (pas adjacent, superposition interdite...)
        QMessageBox::warning(this, "Placement Impossible", QString::fromStdString(e.what()));
    } catch (std::exception& e) {
        QMessageBox::critical(this, "Erreur", e.what());
    }
}
void VuePartie::updateInterface() {
    Partie& partie = Partie::get_instance();
    if (partie.get_joueurs().empty()) return;

    Joueur* joueur = partie.get_joueurs()[indexJoueurCourant];

    if (joueur) {
        // 1. Infos Texte
        labelNomJoueur->setText("Architecte : " + QString::fromStdString(joueur->getNom()));
        lcdPierres->display(joueur->get_nb_pierres());

        // 2. Score (Mise à jour du tableau)
        vueScore->updateScore(joueur);

        // 3. Plateau
        vuePlateau->setCite(joueur->get_cite());

        // 4. Chantier
        vueChantier->updateChantier();

        // 5. Boutons
        if (joueur->get_cite()->get_tuile_temporaire() != nullptr) {
            btnRotation->setEnabled(true);
            btnAnnuler->setEnabled(true);
            btnPlacer->setEnabled(true);

            // On active Confirmer SEULEMENT si "Placer" a réussi (backend a des coordonnes temp)
            bool placementFait = !joueur->get_cite()->get_position_temporaire().empty();
            btnConfirmer->setEnabled(placementFait);

            vueChantier->setEnabled(false);
        } else {
            btnPlacer->setEnabled(false);
            btnConfirmer->setEnabled(false);
            btnRotation->setEnabled(false);
            btnAnnuler->setEnabled(false);
            vueChantier->setEnabled(true);
        }
    }
}

void VuePartie::onConfirmerClicked() {
    try {
        Partie& partie = Partie::get_instance();
        Joueur* joueur = partie.get_joueurs()[indexJoueurCourant];

        // 1. Validation définitive dans le backend
        joueur->confirmer_emplacement(*partie.get_chantier());

        // 2. Message de succès
        QMessageBox::information(this, "Succès", "Tuile validée ! Au joueur suivant.");

        // 3. Gestion du Tour (Passage au suivant)
        indexJoueurCourant++;
        if (indexJoueurCourant >= partie.getNbJoueurs()) {
            indexJoueurCourant = 0;

            // --- GESTION FIN DE MANCHE (Optionnel mais recommandé) ---
            // Si c'était le dernier joueur et qu'il ne reste qu'une tuile
            // Le backend gère le refill souvent dans maj_chantier, donc on laisse faire.
        }

        // 4. Rafraichissement total (Change de cité, de score, etc.)
        updateInterface();

    } catch (std::exception& e) {
        QMessageBox::critical(this, "Erreur Critique", e.what());
    }
}
