#include "MainWindow.h"

MainWindow::MainWindow(QWidget *parent) : QMainWindow(parent) {
    stackedWidget = new QStackedWidget(this);
    setCentralWidget(stackedWidget);

    vueMenu = new VueMenu(this);
    vuePartie = new VuePartie(this);

    stackedWidget->addWidget(vueMenu);   // Index 0
    stackedWidget->addWidget(vuePartie); // Index 1

    // Connexion du signal du menu vers le slot de la fenetre principale
    connect(vueMenu, &VueMenu::signalLancerPartie, this, &MainWindow::lancerPartie);

    resize(1200, 800); // Taille de départ confortable
}

void MainWindow::lancerPartie() {
    // Ici, plus tard, vous récupérerez les infos du menu pour configurer la Partie
    stackedWidget->setCurrentIndex(1); // Passe à la vue du jeu
}
