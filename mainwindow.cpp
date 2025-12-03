#include "mainwindow.h"
#include "./ui_mainwindow.h"
#include <QHBoxLayout> // Pour aligner les tuiles
#include <QPushButton> // Pour les tuiles du chantier
#include <QDebug>
#include <QMessageBox>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    // 1. On initialise une partie si elle n'existe pas encore
    // (C'est ton Singleton, donc s'il est déjà créé ailleurs, il le récupère)
    bool variantes[5] = {false};
    std::vector<std::string> noms = {"Paul", "Iyed"};
    Partie::get_instance(2, true, variantes, noms);

    // 2. On affiche les infos du premier joueur
    miseAJourInterface();
}

MainWindow::~MainWindow()
{
    delete ui;
}

// Fonction appelée quand on clique sur "Fin de tour"
void MainWindow::on_boutonSuivant_clicked()
{
    qDebug() << "Clic bouton ! Index avant :" << indexJoueurCourant;

    indexJoueurCourant++;

    qDebug() << "Index apres :" << indexJoueurCourant;

    miseAJourInterface();
}

void MainWindow::miseAJourInterface()
{
    // A. Récupérer la partie
    Partie& partie = Partie::get_instance();

    // B. Récupérer la liste des joueurs
    // ATTENTION : Si tu n'as pas fait de getter "getJoueurs()", on utilise determiner_classement()
    // pour avoir la liste.
    std::vector<Joueur*> listeJoueurs = partie.getJoueurs();

    if (listeJoueurs.empty()) return;

    // C. Trouver le joueur courant (modulo pour boucler)
    int vraiIndex = indexJoueurCourant % listeJoueurs.size();
    Joueur* joueurActuel = listeJoueurs[vraiIndex];

    // D. Mettre à jour les textes (Labels)
    // QString::fromStdString convertit le string C++ en texte Qt
    ui->labelNomJoueur->setText("Joueur : " + QString::fromStdString(joueurActuel->getNom()));

    // QString::number convertit un int en texte
    ui->labelPierres->setText("Pierres : " + QString::number(joueurActuel->get_nb_pierres()));


    // E. (Bonus) Mettre à jour le Chantier
    // Pour l'instant, on met juste un texte dans la zone chantier pour tester
    if (ui->containerChantier->layout() == nullptr) {
        // Si pas de layout, on en crée un
        new QHBoxLayout(ui->containerChantier);
    }

    // On vide le chantier (suppression des anciens boutons)
    QLayout* layout = ui->containerChantier->layout();
    QLayoutItem* item;
    while ((item = layout->takeAt(0)) != nullptr) {
        delete item->widget();
        delete item;
    }

    // On ajoute des boutons pour chaque tuile du chantier
    // (Ici on simule qu'il y a 3 tuiles dispos, plus tard on demandera au Chantier sa taille réelle)
    for(int i=0; i<3; ++i) {
        QPushButton* btn = new QPushButton("Tuile " + QString::number(i) + "\n(Cout: " + QString::number(i) + ")");
        btn->setMinimumSize(80, 80);

        // ASTUCE : On stocke le numéro de la tuile DANS le bouton
        btn->setProperty("indexTuile", i);

        // On connecte le clic à la fonction
        connect(btn, &QPushButton::clicked, this, &MainWindow::onTuileClicked);

        layout->addWidget(btn);
    }
}
// Tout en bas de mainwindow.cpp

void MainWindow::onTuileClicked()
{
    // 1. Quel bouton a été cliqué ?
    QPushButton* boutonClique = qobject_cast<QPushButton*>(sender());
    if (!boutonClique) return;

    // 2. Quelle est la tuile ?
    int indexTuile = boutonClique->property("indexTuile").toInt();

    // 3. Qui joue ?
    Partie& partie = Partie::get_instance();
    // Utilise determiner_classement() ou getJoueurs() selon ce que tu as
    std::vector<Joueur*> joueurs = partie.determiner_classement();
    Joueur* joueurActuel = joueurs[indexJoueurCourant % joueurs.size()];

    try {
        // 4. On triche un peu pour le test (on crée un chantier temporaire)
        // car on n'a pas encore fait partie.getChantier()
        static Chantier fauxChantier(2);

        // 5. On tente l'achat
        joueurActuel->choisir_tuile(indexTuile, fauxChantier);

        // 6. Succès !
        QMessageBox::information(this, "Achat",
                                 "Tuile " + QString::number(indexTuile) + " achetée !");

        // 7. On rafraîchit pour voir les pierres diminuer
        miseAJourInterface();

    } catch (const std::exception& e) {
        QMessageBox::warning(this, "Erreur", e.what());
    }
}
