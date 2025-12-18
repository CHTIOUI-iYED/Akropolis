#include "mainwindow.h"
#include <QMessageBox>
#include <vector>
#include <string>
#include "jeu/Partie.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
{
    // 1. Configuration de la fenêtre principale
    resize(1280, 720);
    setWindowTitle("Akropolis");

    // 2. Création du gestionnaire de pages
    stackedWidget = new QStackedWidget(this);
    setCentralWidget(stackedWidget);

    // 3. Création des Vues
    vueMenu = new VueMenu(this);
    vuePartie = new VuePartie(this);

    // 4. Ajout des vues à la pile
    stackedWidget->addWidget(vueMenu);
    stackedWidget->addWidget(vuePartie);

    // 5. Connexion du Signal (Menu) au Slot (MainWindow)
    // Quand le bouton "Lancer" du menu est cliqué, on exécute onLancerPartie()
    connect(vueMenu, &VueMenu::signalLancerPartie, this, &MainWindow::onLancerPartie);
}

MainWindow::~MainWindow() {
    // Qt gère la destruction automatique des enfants (widgets)
}

void MainWindow::onLancerPartie() {
    try {
        // --- A. RECUPERATION DES DONNEES (Depuis le Menu Qt) ---
        int nbJoueurs = vueMenu->getNbJoueurs();
        QVector<QString> nomsQt = vueMenu->getNomsJoueurs();
        QVector<bool> variantesQt = vueMenu->getVariantes();
        bool estSolo = vueMenu->isModeSolo();

        // --- B. CONVERSION DES DONNEES (Qt -> C++ Standard) ---

        // 1. Conversion des Noms (QVector<QString> -> std::vector<std::string>)
        std::vector<std::string> nomsStd;
        for(const QString& nom : std::as_const(nomsQt)) {
            nomsStd.push_back(nom.toStdString());
        }

        // 2. Conversion des Variantes (QVector<bool> -> bool[5])
        bool tabVariantes[5];
        for(int i = 0; i < 5; ++i) {
            // .value(i, false) renvoie false si l'index n'existe pas (sécurité)
            tabVariantes[i] = variantesQt.value(i, false);
        }

        // --- C. INITIALISATION DU MOTEUR DE JEU (SINGLETON) ---

        if (estSolo) {
            // ============ MODE SOLO ============
            // 1. Récupérer le nom du joueur humain (le premier de la liste)
            std::string nomHumain = "Humain";
            if (!nomsStd.empty()) {
                nomHumain = nomsStd[0];
            }

            // 2. Récupérer et convertir la difficulté
            int diff = vueMenu->getNiveauDifficulte(); // 0=Facile, 1=Moyen, 2=Difficile
            std::string niveauStr = "moyen";
            if (diff == 0) niveauStr = "facile";
            else if (diff == 2) niveauStr = "difficile";

            // 3. Appel du Singleton (Version Solo)
            Partie::get_instance(true, tabVariantes, nomHumain, niveauStr);
        }
        else {
            // ============ MODE MULTI ============
            // Appel du Singleton (Version Multi - Ton code d'origine)
            Partie::get_instance(nbJoueurs, true, tabVariantes, nomsStd);
        }

        // --- D. CHANGEMENT D'AFFICHAGE ---

        // On demande à la VuePartie de se mettre à jour avec les nouvelles données
        vuePartie->updateInterface();

        // On bascule l'affichage sur le jeu
        stackedWidget->setCurrentWidget(vuePartie);

    }
    catch (std::exception& e) {
        // Si le backend lève une erreur (ex: nb joueurs invalide), on affiche une popup
        QMessageBox::critical(this, "Erreur de lancement", e.what());
    }
    catch (...) {
        QMessageBox::critical(this, "Erreur", "Une erreur inconnue est survenue lors du lancement.");
    }
}
