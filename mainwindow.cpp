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
        bool estSolo = vueMenu->isModeSolo(); // Pas utilisé dans le constructeur Partie actuel, mais utile pour plus tard
        Q_UNUSED(estSolo);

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
        // On appelle la méthode statique get_instance pour créer la Partie unique
        // Paramètres : (int j, bool c, const bool var[5], const std::vector<std::string>& noms)
        // 'false' pour le paramètre 'courante' car c'est géré différemment ou mode graphique

        Partie& partie = Partie::get_instance(nbJoueurs, true, tabVariantes, nomsStd);

        // --- D. CHANGEMENT D'AFFICHAGE ---

        // On demande à la VuePartie de se mettre à jour avec les nouvelles données (Noms, Pierres, etc.)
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
