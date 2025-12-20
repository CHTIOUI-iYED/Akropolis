#include "vuepartie.h"
#include <QMessageBox>
#include <QString>
#include <iostream>
#include <QApplication>
#include "exceptions/JoueurException.h"
#include "jeu/IllustreConstructeur.h"
#include "jeu/Caretaker.h"
#include "jeu/momen.h"

VuePartie::VuePartie(QWidget *parent) : QWidget(parent) {

    // --- 0. INITIALISATION VARIABLE MEMOIRE ---
    indexTuileSelectionnee = -1;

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
    vueChantier = new VueChantier(this);
    vueChantier->setFixedHeight(160);
    layoutGauche->addWidget(vueChantier, 0);

    connect(vueChantier, &VueChantier::tuileSelectionnee, this, &VuePartie::onTuileChantierChoisie);

    layoutPrincipal->addLayout(layoutGauche, 3);


    // ==============================================
    // B. COLONNE DE DROITE (Infos + Score + Boutons)
    // ==============================================
    layoutDroit = new QVBoxLayout();

    // --- SÉLECTEUR DE VUE (POUR VOIR L'IA) ---
    QLabel* labelVue = new QLabel("Voir la Cité de :");
    labelVue->setStyleSheet("font-weight: bold; margin-top: 10px;");
    layoutDroit->addWidget(labelVue);

    comboJoueurVisuel = new QComboBox();
    layoutDroit->addWidget(comboJoueurVisuel);

    // Connexion : Quand on change le nom, on change le plateau affiché
    connect(comboJoueurVisuel, qOverload<int>(&QComboBox::currentIndexChanged), this, &VuePartie::onJoueurVisuelChanged);


    // 1. Infos du Joueur (Nom + Pierres)
    QGroupBox* boxInfos = new QGroupBox("Informations");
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

    // 3. Boutons de Jeu
    btnRotation = new QPushButton("Pivoter Tuile");
    btnConfirmer = new QPushButton("CONFIRMER POSE");

    btnRotation->setStyleSheet("background-color: #e67e22; color: white; font-weight: bold; padding: 8px; border-radius: 5px;");
    btnConfirmer->setStyleSheet("background-color: #27ae60; color: white; font-weight: bold; padding: 8px; border-radius: 5px;");

    layoutDroit->addWidget(btnRotation);
    layoutDroit->addWidget(btnConfirmer);

    // 4. Bouton Annuler
    btnAnnuler = new QPushButton("ANNULER CHOIX");
    btnAnnuler->setStyleSheet("background-color: #e74c3c; color: white; font-weight: bold;");
    btnAnnuler->setEnabled(false);
    layoutDroit->addWidget(btnAnnuler);

    // 5. Bouton Sauvegarder
    layoutDroit->addStretch();
    btnSauvegarder = new QPushButton("Sauvegarder et Quitter");
    btnSauvegarder->setStyleSheet("background-color: #c0392b; color: white;");
    layoutDroit->addWidget(btnSauvegarder);

    layoutPrincipal->addLayout(layoutDroit, 1);

    btnPlacer = new QPushButton("PLACER / VÉRIFIER");
    btnPlacer->setStyleSheet("background-color: #3498db; color: white; font-weight: bold; padding: 8px; border-radius: 5px;");
    layoutDroit->addWidget(btnPlacer);
    connect(btnPlacer, &QPushButton::clicked, this, &VuePartie::onPlacerClicked);


    // --- 2. CONNEXIONS ---
    connect(btnRotation, &QPushButton::clicked, this, &VuePartie::onRotationClicked);
    connect(btnConfirmer, &QPushButton::clicked, this, &VuePartie::onConfirmerClicked);
    connect(btnAnnuler, &QPushButton::clicked, this, &VuePartie::onAnnulerClicked);
    connect(btnSauvegarder, &QPushButton::clicked, this, &VuePartie::onSauvegarderClicked);

    // États initiaux
    btnConfirmer->setEnabled(false);
    btnRotation->setEnabled(false);
    tuileEnCoursDePlacement = false;
    indexJoueurCourant = 0;
    btnPlacer->setEnabled(false);
}


void VuePartie::onAnnulerClicked() {
    Partie& partie = Partie::get_instance();
    Joueur* joueur = partie.get_joueurs()[indexJoueurCourant];

    joueur->changer_tuile();
    indexTuileSelectionnee = -1;
    updateInterface();
}

void VuePartie::onRotationClicked() {
    Partie& partie = Partie::get_instance();
    Joueur* joueur = partie.get_joueurs()[indexJoueurCourant];

    Tuile* tuileTemp = joueur->get_cite()->get_tuile_temporaire();
    if (tuileTemp != nullptr) {
        tuileTemp->rotation_tuile(1);
        vuePlateau->recreerInterface();
    }
}

void VuePartie::onJoueurVisuelChanged() {
    // Quand on change la sélection dans la liste, on met à jour l'affichage
    updateInterface();
}


void VuePartie::onSauvegarderClicked() {
    // Récupérer l'instance du jeu
    Partie& partie = Partie::get_instance();

    // Créer le Memento
    Memento m = partie.creerMemento();

    // Sauvegarder via le Caretaker
    Caretaker caretaker;
    caretaker.sauvegarderMemento(m, "savegame_qt.txt");

    // Petit message de confirmation
    QMessageBox::information(this, "Sauvegarde", "La partie a été sauvegardée avec succès !");
}


void VuePartie::onTuileChantierChoisie(int index) {
    try {
        Partie& partie = Partie::get_instance();
        Joueur* joueur = partie.get_joueurs()[indexJoueurCourant];

        // Vérification de sécurité : on ne peut pas choisir si on regarde le plateau d'un autre
        if (comboJoueurVisuel->currentIndex() != indexJoueurCourant) {
            // Optionnel : Forcer la vue sur le joueur courant
            comboJoueurVisuel->setCurrentIndex(indexJoueurCourant);
            // Ou juste return;
        }

        indexTuileSelectionnee = index;
        joueur->choisir_tuile(index, *partie.get_chantier());

        updateInterface();

    } catch (std::exception& e) {
        QMessageBox::warning(this, "Action Impossible", e.what());
    }
}

void VuePartie::onPlacerClicked() {
    Partie& partie = Partie::get_instance();
    Joueur* joueur = partie.get_joueurs()[indexJoueurCourant];

    std::vector<Coordonnee> selection = vuePlateau->getSelection();

    if (selection.size() != 3) {
        QMessageBox::warning(this, "Attention", "Vous devez sélectionner exactement 3 cases sur le plateau.");
        return;
    }

    Tuile* tuileMain = joueur->get_cite()->get_tuile_temporaire();
    if (!tuileMain) {
        QMessageBox::warning(this, "Attention", "Aucune tuile sélectionnée dans le chantier.");
        return;
    }

    try {
        joueur->placer_tuiles_temporairement(selection[0], selection[1], selection[2], tuileMain);
        updateInterface();
        btnConfirmer->setEnabled(true);

    } catch (JoueurException& e) {
        QMessageBox::warning(this, "Placement Impossible", QString::fromStdString(e.what()));
    } catch (std::exception& e) {
        QMessageBox::critical(this, "Erreur", e.what());
    }
}

// =========================================================
// C'EST ICI QUE LA MAGIE DU CHANGEMENT DE VUE OPÈRE
// =========================================================
void VuePartie::updateInterface() {
    Partie& partie = Partie::get_instance();
    std::vector<Joueur*>& joueurs = partie.get_joueurs();
    if (joueurs.empty()) return;

    // 1. Remplissage de la ComboBox (si vide au début)
    if (comboJoueurVisuel->count() == 0) {
        for (Joueur* j : joueurs) {
            comboJoueurVisuel->addItem(QString::fromStdString(j->getNom()));
        }
    }

    // 2. Qui est le vrai joueur actif ? (C'est à qui de jouer)
    Joueur* joueurActif = joueurs[indexJoueurCourant];

    // 3. Qui veut-on regarder ? (Sélection dans la liste)
    int indexVisuel = comboJoueurVisuel->currentIndex();
    if (indexVisuel < 0 || indexVisuel >= (int)joueurs.size()) indexVisuel = 0;

    Joueur* joueurVu = joueurs[indexVisuel];

    // --- MISE À JOUR VISUELLE ---

    // A. Infos en haut à droite
    labelNomJoueur->setText("Plateau de : " + QString::fromStdString(joueurVu->getNom()));

    // On affiche les pierres du joueur qu'on regarde (pour comprendre son jeu)
    lcdPierres->display(joueurVu->get_nb_pierres());

    // B. Score
    vueScore->updateScore(joueurVu);

    // C. Plateau (LE PLUS IMPORTANT : On affiche la cité du joueur sélectionné)
    vuePlateau->setCite(joueurVu->get_cite());

    // D. Chantier (Toujours le même pour tout le monde)
    vueChantier->updateChantier();
    if (indexTuileSelectionnee != -1) {
        vueChantier->forcerSelection(indexTuileSelectionnee);
    }

    // --- GESTION DES BOUTONS ---
    // On ne peut cliquer sur les boutons que si :
    // 1. C'est MON tour (indexJoueurCourant)
    // 2. Je regarde MON plateau (indexVisuel == indexJoueurCourant)

    bool estSurMonPlateau = (indexVisuel == indexJoueurCourant);

    if (estSurMonPlateau && joueurActif->get_cite()->get_tuile_temporaire() != nullptr) {
        // J'ai une tuile en main et je suis sur mon plateau -> J'active
        btnRotation->setEnabled(true);
        btnAnnuler->setEnabled(true);
        btnPlacer->setEnabled(true);

        bool placementFait = !joueurActif->get_cite()->get_position_temporaire().empty();
        btnConfirmer->setEnabled(placementFait);

        // On désactive le chantier pour éviter de piocher une 2ème fois
        vueChantier->setEnabled(false);

    } else {
        // Je regarde l'IA ou un autre joueur -> Je ne touche à rien
        btnPlacer->setEnabled(false);
        btnConfirmer->setEnabled(false);
        btnRotation->setEnabled(false);
        btnAnnuler->setEnabled(false);

        // Le chantier reste actif seulement si c'est mon tour, même si je regarde ailleurs
        // (Mais on désactive quand même pour éviter les confusions)
        vueChantier->setEnabled(estSurMonPlateau);
    }
}

void VuePartie::onConfirmerClicked() {
    try {
        Partie& partie = Partie::get_instance();
        Joueur* joueur = partie.get_joueurs()[indexJoueurCourant];

        // 1. Validation définitive
        joueur->confirmer_emplacement(*partie.get_chantier());
        // Paiement des pierres
        //zzzzzzzzzzzzzzzzzzzzzzzzz
        joueur->changer_tuile();

        if (indexTuileSelectionnee != -1) {
            joueur->debiter_pierres(indexTuileSelectionnee);
            indexTuileSelectionnee = -1;
        }
        if (partie.get_chantier()->est_vide()) {
            std::vector<Joueur*> classement = partie.determiner_classement();

            QString msg = "Partie Terminée !\n\nClassement Final :\n";
            for (size_t i = 0; i < classement.size(); ++i) {
                msg += QString("%1. %2 : %3 points\n")
                .arg(i + 1)
                    .arg(QString::fromStdString(classement[i]->getNom()))
                    .arg(classement[i]->get_score().get_valeur_score());
            }

            QMessageBox::information(this, "Fin de Partie", msg);
            this->close(); // Ferme la fenêtre du jeu
            return; // On arrête tout ici
        }
        QMessageBox::information(this, "Succès", "Tuile validée ! Au joueur suivant.");

        // 2. Passage au joueur suivant
        indexJoueurCourant++;
        if (indexJoueurCourant >= (int)partie.get_joueurs().size()) {
            indexJoueurCourant = 0;
            // Gestion fin de manche ici si besoin
        }

        // ======================= BOUCLE IA =======================
        Joueur* prochainJoueur = partie.get_joueurs()[indexJoueurCourant];

        while (dynamic_cast<IllustreConstructeur*>(prochainJoueur) != nullptr) {

            // L'IA joue
            prochainJoueur->jouer_tour(*partie.get_chantier(), *partie.get_variantes());
            prochainJoueur->changer_tuile();
            if (partie.get_chantier()->est_vide()) {
                std::vector<Joueur*> classement = partie.determiner_classement();

                QString msg = "Partie Terminée (Fin du chantier) !\n\nClassement Final :\n";
                for (size_t i = 0; i < classement.size(); ++i) {
                    msg += QString("%1. %2 : %3 points\n")
                    .arg(i + 1)
                        .arg(QString::fromStdString(classement[i]->getNom()))
                        .arg(classement[i]->get_score().get_valeur_score());
                }

                QMessageBox::information(this, "Fin de Partie", msg);
                this->close();
                return;
            }
            // Joueur suivant
            indexJoueurCourant++;
            if (indexJoueurCourant >= (int)partie.get_joueurs().size()) {
                indexJoueurCourant = 0;
            }
            prochainJoueur = partie.get_joueurs()[indexJoueurCourant];
        }
        // =========================================================

        // 3. RETOUR À LA VUE DE L'HUMAIN
        // Quand c'est de nouveau à toi, on force l'affichage sur ton plateau
        // pour que tu voies ton jeu immédiatement.
        comboJoueurVisuel->setCurrentIndex(indexJoueurCourant);

        // 4. Rafraichissement
        updateInterface();

    } catch (std::exception& e) {
        QMessageBox::critical(this, "Erreur Critique", e.what());
    }
}
