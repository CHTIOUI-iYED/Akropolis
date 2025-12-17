#pragma once
#include <QWidget>
#include <QTableWidget>
#include <QLabel>
#include <QVBoxLayout>
#include "jeu/Joueur.h" // Pour accéder aux scores

class VueScore : public QWidget {
    Q_OBJECT

public:
    explicit VueScore(QWidget *parent = nullptr);

    // Méthode pour mettre à jour l'affichage selon le joueur
    void updateScore(Joueur* joueur);

private:
    QTableWidget* tableauScore;
    QLabel* labelTotal;
};
