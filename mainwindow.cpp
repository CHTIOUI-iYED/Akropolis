#include "mainwindow.h"
#include <QMessageBox>
#include <QDebug>

// C'est ici qu'on inclurait ton Backend plus tard :
// #include "Partie.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
{
    resize(1280, 720);
    setWindowTitle("Projet Akropolis");

    // Widget qui permet de changer de page (Menu -> Jeu)
    stackedWidget = new QStackedWidget(this);
    setCentralWidget(stackedWidget);

    // 1. Création et ajout du Menu
    vueMenu = new VueMenu(this);
    stackedWidget->addWidget(vueMenu);

    // 2. Création de la VuePartie (vide pour l'instant)
    vuePartie = new VuePartie(this);
    stackedWidget->addWidget(vuePartie);

    // 3. Connexion : Quand le Menu dit "Lancer", on appelle la méthode onLancerPartie
    connect(vueMenu, &VueMenu::signalLancerPartie, this, &MainWindow::onLancerPartie);
}

MainWindow::~MainWindow() {
}

void MainWindow::onLancerPartie() {
    // --- C'est ICI qu'on utilise tes fichiers fournis ! ---

    // 1. On récupère les infos du Menu (Qt)
    int nbJoueurs = vueMenu->getNbJoueurs();
    QVector<QString> nomsQt = vueMenu->getNomsJoueurs();
    QVector<bool> variantesQt = vueMenu->getVariantes();
    bool estSolo = vueMenu->isModeSolo();

    // 2. On prépare les données pour TON code C++ (Partie.h)
    // Conversion QVector -> std::vector
    std::vector<std::string> nomsStd;
    for(const QString& n : nomsQt) {
        nomsStd.push_back(n.toStdString());
    }

    // Conversion QVector -> tableau bool[5]
    bool tabVariantes[5];
    for(int i=0; i<5; ++i) tabVariantes[i] = variantesQt.value(i, false);

    // --- ZONE DE TEST VISUEL ---
    QString message = "Lancement de la partie !\n\n";
    message += "Joueurs : " + QString::number(nbJoueurs) + "\n";
    for(int i=0; i<nomsQt.size(); ++i) {
        message += " - " + nomsQt[i] + "\n";
    }
    if(estSolo) message += "(Mode SOLO activé)\n";

    QMessageBox::information(this, "Debug", message);

    // 3. Plus tard, on décommentera cette ligne pour créer la vraie Partie :
    // Partie::get_instance(nbJoueurs, true, tabVariantes, nomsStd);

    // 4. On change l'écran pour afficher le jeu
    stackedWidget->setCurrentWidget(vuePartie);
}
