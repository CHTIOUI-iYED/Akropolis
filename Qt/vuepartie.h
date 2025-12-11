#pragma once
#include <QWidget>
#include "VuePlateau.h"
#include <QLabel>
#include <QPushButton>

class VuePartie : public QWidget {
    Q_OBJECT
private:
    VuePlateau* vuePlateau; // La cité
    QWidget* vueChantier;   // Le bas de l'écran
    QWidget* vueScore;      // Le panneau latéral

    QLabel* labelInfoJoueur;
    QPushButton* btnRotation;
    QPushButton* btnConfirmer;

public:
    explicit VuePartie(QWidget *parent = nullptr);
    void setupChantier(); // Méthode pour construire la zone chantier
    void setupScore();    // Méthode pour construire la zone score
};
