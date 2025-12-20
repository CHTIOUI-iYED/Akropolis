#include "vuescore.h"
#include <QHeaderView>
// AJOUT INDISPENSABLE pour accéder aux variantes et déclencher le calcul
#include "jeu/Partie.h"

VueScore::VueScore(QWidget *parent) : QWidget(parent) {
    QVBoxLayout* layout = new QVBoxLayout(this);

    // Titre
    QLabel* titre = new QLabel("SCORE ACTUEL");
    titre->setStyleSheet("font-weight: bold; font-size: 14px; color: #2c3e50;");
    titre->setAlignment(Qt::AlignCenter);
    layout->addWidget(titre);

    // Tableau
    tableauScore = new QTableWidget(5, 3, this); // 5 Lignes (Types), 3 Colonnes (Info)
    QStringList headers;
    headers << "Type" << "Points" << "Étoiles";
    tableauScore->setHorizontalHeaderLabels(headers);
    tableauScore->verticalHeader()->setVisible(false);
    tableauScore->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    tableauScore->setEditTriggers(QAbstractItemView::NoEditTriggers); // Lecture seule
    tableauScore->setFixedHeight(180);

    layout->addWidget(tableauScore);

    // Total
    labelTotal = new QLabel("Total : 0");
    labelTotal->setStyleSheet("font-size: 16px; font-weight: bold; color: #e74c3c; margin-top: 10px;");
    labelTotal->setAlignment(Qt::AlignCenter);
    layout->addWidget(labelTotal);
}

void VueScore::updateScore(Joueur* joueur) {
    if (!joueur) return;

    // --- CORRECTION : CALCUL DU SCORE ---
    // 1. On récupère les variantes activées dans la Partie
    // (Assure-toi que Partie::get_instance() est bien accessible ici)
    const std::vector<bool>* variantes = Partie::get_instance().get_variantes();


    // 2. On lance le calcul du score (Backend)
    // Cela va mettre à jour les attributs 'points_quartiers' et 'etoiles_places' du joueur
    if (variantes) joueur->get_score().maj_score(joueur->get_cite(), *variantes);
    // ------------------------------------

    Score& s = joueur->get_score();

    // Liste des types pour l'affichage
    QStringList types = {"Habitations", "Marchés", "Casernes", "Temples", "Jardins"};

    // Remplissage du tableau
    for(int i=0; i<5; ++i) {
        // Colonne 1 : Type
        tableauScore->setItem(i, 0, new QTableWidgetItem(types[i]));

        // Colonne 2 : Points bruts (quartiers)
        tableauScore->setItem(i, 1, new QTableWidgetItem(QString::number(s.get_points_quartiers()[i])));

        // Colonne 3 : Étoiles
        tableauScore->setItem(i, 2, new QTableWidgetItem(QString::number(s.get_etoiles_places()[i])));
    }

    // Mise à jour du total
    labelTotal->setText("Total : " + QString::number(s.get_valeur_score()));
}
